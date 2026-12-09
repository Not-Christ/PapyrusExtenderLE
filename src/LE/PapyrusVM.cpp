#include "LE/PapyrusVM.h"
#include "LE/RE/Forms.h"

#include <cstdio>

namespace RE::BSScript
{
    namespace
    {
        void BindObjectID(SmartPtr<Object>& a_objPtr, const void* a_srcData, std::uint32_t a_typeID, Internal::VirtualMachine* a_vm) noexcept
        {
            if (!a_objPtr || !a_objPtr->classPtr || !a_vm) {
                return;
            }
            std::uint32_t resolvedTypeID = 0;
            BSFixedString className(a_objPtr->classPtr->GetName());
            if (a_vm->GetFormTypeID(className, resolvedTypeID)) {
                auto* handlePolicy = a_vm->GetObjectHandlePolicy();
                const VMHandle handle = handlePolicy->GetHandleForObject(a_typeID, a_srcData);
                if (handlePolicy->HandleIsType(resolvedTypeID, handle) || handle == handlePolicy->EmptyHandle()) {
                    if (auto* bindPolicy = a_vm->GetObjectBindPolicy()) {
                        bindPolicy->BindObject(a_objPtr, handle);
                    }
                }
            }
        }
    }

    Internal::VirtualMachine* Internal::VirtualMachine::GetSingleton() noexcept
    {
#ifdef PO3_PE_UNIT_TESTS
        return nullptr;
#else
        // Verified against SKSE 1.7.3 PapyrusVM.cpp:5 and libSkyrim SkyrimVM.cpp:9:
        // SkyrimVM** g_skyrimVM = (SkyrimVM**)0x012E568C;
        // SkyrimVM::m_state (VMState*) is at offset +0x100 (STATIC_ASSERT in libSkyrim SkyrimVM.h).
        const auto skyrimVM = *reinterpret_cast<std::uintptr_t*>(LEAddr::Reloc(LEAddr::g_skyrimVM));
        if (!skyrimVM) {
            return nullptr;
        }
        return *reinterpret_cast<VirtualMachine**>(skyrimVM + 0x100);
#endif
    }

    void Internal::VirtualMachine::TraceForm(const TESForm* a_form, const char* a_msg, VMStackID a_stackID, ErrorLogger::Severity a_severity) noexcept
    {
        char buf[512];
        if (a_form) {
            std::snprintf(buf, sizeof(buf), "[Form 0x%08X] %s", a_form->GetFormID(), a_msg ? a_msg : "");
        } else {
            std::snprintf(buf, sizeof(buf), "[Form None] %s", a_msg ? a_msg : "");
        }
        TraceStack(buf, a_stackID, a_severity);
    }

    std::vector<BSFixedString> Internal::VirtualMachine::GetAttachedScriptNames(VMHandle a_handle) noexcept
    {
        std::vector<BSFixedString> names;
#ifndef PO3_PE_UNIT_TESTS
        struct Collector final : IForEachScriptObjectFunctor
        {
            std::vector<BSFixedString>& out;
            explicit Collector(std::vector<BSFixedString>& o) : out(o) {}
            std::uint32_t Visit(Object* a_obj, bool) override
            {
                if (a_obj && a_obj->classPtr) {
                    out.emplace_back(a_obj->classPtr->GetName());
                }
                return 1; // continue
            }
        } collector(names);

        ForEachAttachedObject(a_handle, &collector);
#else
        (void)a_handle;
#endif
        return names;
    }

    VMTypeID GetTypeIDFromFormTypeID(std::uint32_t a_formTypeID, Internal::VirtualMachine* a_vm) noexcept
    {
        if (!a_vm) {
            return 0;
        }
        SmartPtr<ObjectTypeInfo> classPtr;
        if (a_vm->GetScriptObjectType(a_formTypeID, classPtr) && classPtr) {
            return classPtr->GetTypeID();
        }
        return 0;
    }

    void PackHandle(Variable* a_dst, const void* a_src, std::uint32_t a_typeID, Internal::VirtualMachine* a_vm) noexcept
    {
        a_dst->SetNone();
        if (!a_src || !a_vm) {
            return;
        }

        SmartPtr<ObjectTypeInfo> classPtr;
        if (!a_vm->GetScriptObjectType(a_typeID, classPtr) || !classPtr) {
            return;
        }

        auto* handlePolicy = a_vm->GetObjectHandlePolicy();
        if (!handlePolicy) {
            return;
        }

        const VMHandle handle = handlePolicy->GetHandleForObject(a_typeID, a_src);

        SmartPtr<Object> objPtr;
        if (!a_vm->FindBoundObject(handle, classPtr->GetName(), objPtr) || !objPtr) {
            BSFixedString className(classPtr->GetName());
            if (a_vm->CreateObject(className, objPtr) && objPtr) {
                BindObjectID(objPtr, a_src, a_typeID, a_vm);
            }
        }

        if (objPtr) {
            a_dst->SetObject(objPtr.get(), classPtr->GetTypeID());
        }
    }

    void* UnpackHandle(const Variable* a_src, std::uint32_t a_typeID) noexcept
    {
        if (!a_src) {
            return nullptr;
        }
        const Object* obj = a_src->GetObject();
        return obj ? obj->Resolve(a_typeID) : nullptr;
    }

    NativeFunctionBase::NativeFunctionBase(const char* a_fnName, const char* a_className, bool a_isStatic, std::uint32_t a_numParams) noexcept
    {
#ifndef PO3_PE_UNIT_TESTS
        using fn_t = NativeFunctionBase*(__thiscall*)(NativeFunctionBase*, const char*, const char*, bool, std::uint32_t);
        reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::NativeFunctionBase_Ctor))(this, a_fnName, a_className, a_isStatic, a_numParams);
#else
        m_fnName = a_fnName;
        m_scriptName = a_className;
        m_isStatic = a_isStatic;
        m_params.numParams = static_cast<std::uint16_t>(a_numParams);
        m_params.realNumParams = static_cast<std::uint16_t>(a_numParams);
#endif
    }

    NativeFunctionBase::~NativeFunctionBase()
    {
#ifndef PO3_PE_UNIT_TESTS
        using fn_t = void(__thiscall*)(NativeFunctionBase*);
        reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::NativeFunctionBase_Dtor))(this);
        m_fnName._data = nullptr;
        m_scriptName._data = nullptr;
        m_stateName._data = nullptr;
        m_unk28._data = nullptr;
#endif
    }

    TypeInfo& NativeFunctionBase::GetParam(std::uint32_t a_idx, BSFixedString& a_nameOut, TypeInfo& a_typeOut) const
    {
#ifndef PO3_PE_UNIT_TESTS
        using fn_t = TypeInfo&(__thiscall*)(const NativeFunctionBase*, std::uint32_t, BSFixedString&, TypeInfo&);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::NativeFunctionBase_GetParam))(this, a_idx, a_nameOut, a_typeOut);
#else
        (void)a_idx; (void)a_nameOut;
        return a_typeOut;
#endif
    }

    std::uint32_t NativeFunctionBase::Invoke(void* a_stackPtr, std::uint32_t a_unk1, Internal::VirtualMachine* a_vm, std::uint32_t a_unk3)
    {
#ifndef PO3_PE_UNIT_TESTS
        using fn_t = std::uint32_t(__thiscall*)(NativeFunctionBase*, void*, std::uint32_t, Internal::VirtualMachine*, std::uint32_t);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::NativeFunctionBase_Invoke))(this, a_stackPtr, a_unk1, a_vm, a_unk3);
#else
        (void)a_stackPtr; (void)a_unk1; (void)a_vm; (void)a_unk3;
        return 0;
#endif
    }

    const BSFixedString& NativeFunctionBase::GetSource() const
    {
#ifndef PO3_PE_UNIT_TESTS
        using fn_t = const BSFixedString&(__thiscall*)(const NativeFunctionBase*);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::NativeFunctionBase_GetSource))(this);
#else
        return m_scriptName;
#endif
    }

    bool NativeFunctionBase::GetParamName(std::uint32_t a_idx, BSFixedString& a_out) const
    {
#ifndef PO3_PE_UNIT_TESTS
        using fn_t = bool(__thiscall*)(const NativeFunctionBase*, std::uint32_t, BSFixedString&);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::NativeFunctionBase_GetParamName))(this, a_idx, a_out);
#else
        (void)a_idx; (void)a_out;
        return false;
#endif
    }
}
