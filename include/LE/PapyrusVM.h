#pragma once

#include "LE/LEAddresses.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <new>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_set>
#include <utility>
#include <vector>

namespace RE
{
    using FormID = std::uint32_t;
    using RefHandle = std::uint32_t;
    using VMHandle = std::uint64_t;
    using VMStackID = std::uint32_t;
    using VMTypeID = std::uint32_t;

    // FormHeap allocation helpers (exact TESV.exe 1.9.32.0 __thiscall ABI)
    inline void* FormHeap_Allocate(std::size_t a_size)
    {
#ifdef PO3_PE_UNIT_TESTS
        return ::operator new(a_size);
#else
        using fn_t = void*(__thiscall*)(void*, std::uint32_t, std::uint32_t, bool);
        void* heap = reinterpret_cast<void*>(LEAddr::Reloc(LEAddr::g_formHeap));
        return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_FormHeap_Alloc))(
            heap, static_cast<std::uint32_t>(a_size), 0, false);
#endif
    }

    inline void FormHeap_Free(void* a_ptr)
    {
        if (!a_ptr) {
            return;
        }
#ifdef PO3_PE_UNIT_TESTS
        ::operator delete(a_ptr);
#else
        using fn_t = void(__thiscall*)(void*, void*, bool);
        void* heap = reinterpret_cast<void*>(LEAddr::Reloc(LEAddr::g_formHeap));
        reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_FormHeap_Free))(heap, a_ptr, false);
#endif
    }

    template <class T>
    T* calloc(std::size_t a_count = 1)
    {
        const std::size_t bytes = sizeof(T) * a_count;
        void* mem = FormHeap_Allocate(bytes);
        if (mem) {
            std::memset(mem, 0, bytes);
        }
        return static_cast<T*>(mem);
    }

    inline void free(void* a_ptr)
    {
        FormHeap_Free(a_ptr);
    }

    // =========================================================================
    // BSFixedString (TESV.exe 1.9.32.0 StringCache ABI, 4 bytes)
    // =========================================================================
#ifdef PO3_PE_UNIT_TESTS
    class BSFixedString
    {
    public:
        const char* _data{ "" };

        BSFixedString() noexcept = default;
        BSFixedString(const char* a_str) : _data(Intern(a_str ? std::string_view(a_str) : std::string_view())) {}
        BSFixedString(std::string_view a_sv) : _data(Intern(a_sv)) {}
        BSFixedString(const std::string& a_str) : _data(Intern(a_str)) {}
        BSFixedString(const BSFixedString& a_rhs) noexcept = default;
        BSFixedString(BSFixedString&& a_rhs) noexcept = default;

        BSFixedString& operator=(const char* a_str)
        {
            _data = Intern(a_str ? std::string_view(a_str) : std::string_view());
            return *this;
        }
        BSFixedString& operator=(std::string_view a_sv)
        {
            _data = Intern(a_sv);
            return *this;
        }
        BSFixedString& operator=(const std::string& a_str)
        {
            _data = Intern(a_str);
            return *this;
        }
        BSFixedString& operator=(const BSFixedString& a_rhs) noexcept = default;
        BSFixedString& operator=(BSFixedString&& a_rhs) noexcept = default;

        const char* data() const noexcept { return _data ? _data : ""; }
        const char* c_str() const noexcept { return _data ? _data : ""; }
        bool empty() const noexcept { return !_data || _data[0] == '\0'; }
        std::size_t size() const noexcept { return std::strlen(c_str()); }
        std::size_t length() const noexcept { return size(); }
        operator std::string_view() const noexcept { return c_str(); }

        bool operator==(const BSFixedString& a_rhs) const noexcept { return _stricmp(c_str(), a_rhs.c_str()) == 0; }
        bool operator==(const char* a_rhs) const noexcept { return _stricmp(c_str(), a_rhs ? a_rhs : "") == 0; }
        bool operator==(std::string_view a_rhs) const noexcept
        {
            const char* s = c_str();
            return std::strlen(s) == a_rhs.size() && _strnicmp(s, a_rhs.data(), a_rhs.size()) == 0;
        }
        bool operator<(const BSFixedString& a_rhs) const noexcept { return _stricmp(c_str(), a_rhs.c_str()) < 0; }

    private:
        static const char* Intern(std::string_view a_sv)
        {
            if (a_sv.empty()) {
                return "";
            }
            static std::mutex                      s_mtx;
            static std::unordered_set<std::string> s_pool;
            std::scoped_lock lk(s_mtx);
            auto [it, _] = s_pool.emplace(a_sv);
            return it->c_str();
        }
    };
    static_assert(sizeof(BSFixedString) == 0x04);
#else
    class BSFixedString
    {
    public:
        const char* _data{ nullptr };

        BSFixedString() noexcept : _data(nullptr) {}

        BSFixedString(const char* a_str) noexcept : _data(nullptr)
        {
            using fn_t = BSFixedString*(__thiscall*)(BSFixedString*, const char*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSFixedString_Ctor))(this, a_str ? a_str : "");
        }

        BSFixedString(std::string_view a_sv) : _data(nullptr)
        {
            std::string tmp(a_sv);
            using fn_t = BSFixedString*(__thiscall*)(BSFixedString*, const char*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSFixedString_Ctor))(this, tmp.c_str());
        }

        BSFixedString(const std::string& a_str) noexcept : BSFixedString(a_str.c_str()) {}

        BSFixedString(const BSFixedString& a_rhs) noexcept : _data(nullptr)
        {
            using fn_t = BSFixedString*(__thiscall*)(BSFixedString*, const BSFixedString&);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSFixedString_CtorCopy))(this, a_rhs);
        }

        BSFixedString(BSFixedString&& a_rhs) noexcept : _data(a_rhs._data)
        {
            a_rhs._data = nullptr;
        }

        ~BSFixedString() noexcept { Release(); }

        void Release() noexcept
        {
            if (_data) {
                using fn_t = void(__thiscall*)(BSFixedString*);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSFixedString_Release))(this);
                _data = nullptr;
            }
        }

        BSFixedString& operator=(const char* a_str) noexcept
        {
            using fn_t = BSFixedString*(__thiscall*)(BSFixedString*, const char*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSFixedString_Set))(this, a_str ? a_str : "");
            return *this;
        }

        BSFixedString& operator=(std::string_view a_sv)
        {
            std::string tmp(a_sv);
            return (*this = tmp.c_str());
        }

        BSFixedString& operator=(const std::string& a_str) noexcept
        {
            return (*this = a_str.c_str());
        }

        BSFixedString& operator=(const BSFixedString& a_rhs) noexcept
        {
            if (this != &a_rhs) {
                using fn_t = BSFixedString*(__thiscall*)(BSFixedString*, const BSFixedString&);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSFixedString_SetCopy))(this, a_rhs);
            }
            return *this;
        }

        BSFixedString& operator=(BSFixedString&& a_rhs) noexcept
        {
            if (this != &a_rhs) {
                Release();
                _data = a_rhs._data;
                a_rhs._data = nullptr;
            }
            return *this;
        }

        const char* data() const noexcept { return _data ? _data : ""; }
        const char* c_str() const noexcept { return _data ? _data : ""; }
        bool empty() const noexcept { return !_data || _data[0] == '\0'; }
        std::size_t size() const noexcept { return std::strlen(c_str()); }
        std::size_t length() const noexcept { return size(); }
        operator std::string_view() const noexcept { return c_str(); }

        bool operator==(const BSFixedString& a_rhs) const noexcept
        {
            return _data == a_rhs._data || _stricmp(c_str(), a_rhs.c_str()) == 0;
        }
        bool operator==(const char* a_rhs) const noexcept
        {
            return _stricmp(c_str(), a_rhs ? a_rhs : "") == 0;
        }
        bool operator==(std::string_view a_rhs) const noexcept
        {
            const char* s = c_str();
            const std::size_t len = std::strlen(s);
            return len == a_rhs.size() && _strnicmp(s, a_rhs.data(), len) == 0;
        }
        bool operator<(const BSFixedString& a_rhs) const noexcept
        {
            return _stricmp(c_str(), a_rhs.c_str()) < 0;
        }
    };
    static_assert(sizeof(BSFixedString) == 0x04);
#endif

    // Forward declarations for form & script types
    class TESForm;
    class BGSBaseAlias;
    class ActiveEffect;
    class BGSRefAlias;
    class BGSLocAlias;

    struct StaticFunctionTag
    {
        enum { kTypeID = 0 };
    };

    // Trait for mapping C++ RE:: types to TESV.exe Papyrus FormTypeID
    template <class T>
    struct PapyrusTypeID
    {
        static constexpr std::uint32_t value = static_cast<std::uint32_t>(T::FORMTYPE);
    };

    template <> struct PapyrusTypeID<TESForm>      { static constexpr std::uint32_t value = 0u;   };
    template <> struct PapyrusTypeID<BGSBaseAlias> { static constexpr std::uint32_t value = 136u; };
    template <> struct PapyrusTypeID<BGSRefAlias>  { static constexpr std::uint32_t value = 137u; };
    template <> struct PapyrusTypeID<BGSLocAlias>  { static constexpr std::uint32_t value = 138u; };
    template <> struct PapyrusTypeID<ActiveEffect> { static constexpr std::uint32_t value = 139u; };

    namespace BSScript
    {
        struct BSSpinLock
        {
            volatile std::uint32_t threadID{ 0 };
            volatile std::uint32_t lockCount{ 0 };

            void Lock() noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = void(__thiscall*)(BSSpinLock*, const char*);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSSpinLock_Lock))(this, nullptr);
#endif
            }

            void Unlock() noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                if (lockCount > 0) {
                    if (--lockCount == 0) {
                        InterlockedExchange(reinterpret_cast<volatile long*>(&threadID), 0);
                    }
                }
#endif
            }
        };
        static_assert(sizeof(BSSpinLock) == 0x08);

        struct BSIntrusiveRefCounted
        {
            volatile long refCount{ 0 };
            std::int32_t IncRef() noexcept { return InterlockedIncrement(&refCount); }
            std::int32_t DecRef() noexcept { return InterlockedDecrement(&refCount); }
        };
        static_assert(sizeof(BSIntrusiveRefCounted) == 0x04);

        template <class T>
        class SmartPtr
        {
        public:
            SmartPtr() noexcept : _ptr(nullptr) {}
            SmartPtr(std::nullptr_t) noexcept : _ptr(nullptr) {}
            explicit SmartPtr(T* a_ptr) noexcept : _ptr(a_ptr) { if (_ptr) _ptr->IncRef(); }
            SmartPtr(const SmartPtr& a_rhs) noexcept : _ptr(a_rhs._ptr) { if (_ptr) _ptr->IncRef(); }
            SmartPtr(SmartPtr&& a_rhs) noexcept : _ptr(a_rhs._ptr) { a_rhs._ptr = nullptr; }
            ~SmartPtr() noexcept { Reset(); }

            SmartPtr& operator=(const SmartPtr& a_rhs) noexcept
            {
                if (this != &a_rhs) {
                    if (a_rhs._ptr) a_rhs._ptr->IncRef();
                    Reset();
                    _ptr = a_rhs._ptr;
                }
                return *this;
            }
            SmartPtr& operator=(SmartPtr&& a_rhs) noexcept
            {
                if (this != &a_rhs) {
                    Reset();
                    _ptr = a_rhs._ptr;
                    a_rhs._ptr = nullptr;
                }
                return *this;
            }

            void Reset() noexcept
            {
                if (_ptr) {
                    if (_ptr->DecRef() == 0) {
                        _ptr->ReleaseOnZero();
                    }
                    _ptr = nullptr;
                }
            }

            T* get() const noexcept { return _ptr; }
            T* operator->() const noexcept { return _ptr; }
            explicit operator bool() const noexcept { return _ptr != nullptr; }

        private:
            T* _ptr;
        };

        struct ErrorLogger
        {
            enum class Severity : std::uint32_t
            {
                kInfo = 0,
                kWarning = 1,
                kError = 2,
                kFatal = 3
            };
        };

        struct TypeInfo
        {
            enum RawType : std::uint32_t
            {
                kNone = 0,
                kObject = 1,
                kString = 2,
                kInt = 3,
                kFloat = 4,
                kBool = 5,
                kNoneArray = 10,
                kObjectArray = 11,
                kStringArray = 12,
                kIntArray = 13,
                kFloatArray = 14,
                kBoolArray = 15,
                kArraysEnd = 16
            };

            VMTypeID type{ kNone };

            RawType GetUnmangledRawType() const noexcept
            {
                if (type < kArraysEnd) {
                    return static_cast<RawType>(type);
                }
                return (type & 1u) ? kObjectArray : kObject;
            }

            bool IsObject() const noexcept { return GetUnmangledRawType() == kObject; }
            bool IsArray() const noexcept
            {
                return (type >= kStringArray && type <= kBoolArray) ||
                       (type >= kArraysEnd && (type & 1u) != 0);
            }
        };
        static_assert(sizeof(TypeInfo) == 0x04);

        struct ObjectTypeInfo : BSIntrusiveRefCounted
        {
            const char*     name;            // 04
            ObjectTypeInfo* parent;          // 08
            const char*     unk0C;           // 0C
            std::uint32_t   flagsAndCounts0; // 10
            std::uint32_t   flagsAndCounts1; // 14
            std::uint32_t   numMemberFuncs;  // 18
            std::uint32_t   dataPtr;         // 1C

            const char* GetName() const noexcept { return name ? name : ""; }
            VMTypeID GetTypeID() const noexcept { return reinterpret_cast<VMTypeID>(this); }
            ObjectTypeInfo* GetParent() const noexcept { return parent; }
            void ReleaseOnZero() noexcept {}
        };
        static_assert(sizeof(ObjectTypeInfo) == 0x20);

        struct IObjectHandlePolicy
        {
            virtual ~IObjectHandlePolicy() = default;
            virtual bool        HandleIsType(std::uint32_t a_typeID, VMHandle a_handle) = 0;       // 01
            virtual bool        IsHandleObjectAvailable(VMHandle a_handle) = 0;                     // 02
            virtual VMHandle    EmptyHandle() = 0;                                                  // 03
            virtual VMHandle    GetHandleForObject(std::uint32_t a_typeID, const void* a_src) = 0;  // 04
            virtual bool        IsREFR(VMHandle a_handle) = 0;                                      // 05
            virtual VMHandle    Unk_06(std::uint32_t, std::uint32_t) = 0;                           // 06
            virtual VMHandle    Unk_07(std::uint32_t, std::uint32_t) = 0;                           // 07
            virtual void*       GetObjectForHandle(std::uint32_t a_typeID, VMHandle a_handle) = 0;  // 08
            virtual void        PersistHandle(VMHandle a_handle) = 0;                               // 09
            virtual void        ReleaseHandle(VMHandle a_handle) = 0;                               // 0A
            virtual void        ConvertHandleToString(VMHandle a_handle, void* a_outStr) = 0;       // 0B

            template <class E>
                requires std::is_enum_v<E>
            VMHandle GetHandleForObject(E a_typeID, const void* a_src)
            {
                return GetHandleForObject(static_cast<std::uint32_t>(a_typeID), a_src);
            }
        };

        struct Object;
        struct Array;
        struct Variable;
        struct Stack;
        struct StackFrame;

        struct ObjectBindPolicy
        {
            void BindObject(SmartPtr<Object>& a_objPtr, VMHandle a_handle) noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = void(__thiscall*)(ObjectBindPolicy*, SmartPtr<Object>&, VMHandle);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::ObjectBindPolicy_BindObject))(this, a_objPtr, a_handle);
#else
                (void)a_objPtr;
                (void)a_handle;
#endif
            }
        };

        struct Object
        {
            std::uint32_t     flagsAndProps; // 00
            ObjectTypeInfo*   classPtr;      // 04
            const char*       currentState;  // 08 (BSFixedString)
            void*             unk0C;         // 0C
            volatile VMHandle handle;        // 10
            volatile long     refCount;      // 18
            std::uint32_t     pad1C;         // 1C

            static IObjectHandlePolicy* GetHandlePolicy() noexcept
            {
#ifdef PO3_PE_UNIT_TESTS
                return nullptr;
#else
                return *reinterpret_cast<IObjectHandlePolicy**>(LEAddr::Reloc(LEAddr::BSScriptObject_HandlePolicy));
#endif
            }

            VMHandle GetHandle() const noexcept
            {
#ifdef PO3_PE_UNIT_TESTS
                return handle;
#else
                using fn_t = VMHandle(__thiscall*)(const Object*);
                return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptObject_GetHandle))(this);
#endif
            }

            ObjectTypeInfo* GetTypeInfo() const noexcept { return classPtr; }

            void IncRef() noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = void(__thiscall*)(Object*);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptObject_IncRefCount))(this);
#endif
            }

            std::int32_t DecRef() noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = std::int32_t(__thiscall*)(Object*);
                return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptObject_DecRefCount))(this);
#else
                return 0;
#endif
            }

            void ReleaseOnZero() noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = void(__thiscall*)(Object*);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptObject_Dtor))(this);
                FormHeap_Free(this);
#endif
            }

            void* Resolve(std::uint32_t a_typeID) const noexcept
            {
                auto* policy = GetHandlePolicy();
                if (!policy) {
                    return nullptr;
                }
                const VMHandle h = GetHandle();
                if (policy->HandleIsType(a_typeID, h) && policy->IsHandleObjectAvailable(h)) {
                    return policy->GetObjectForHandle(a_typeID, h);
                }
                return nullptr;
            }
        };
        static_assert(offsetof(Object, handle) == 0x10);
        static_assert(sizeof(Object) == 0x20);

        struct Variable : TypeInfo
        {
            union Data
            {
                std::int32_t  i;
                std::uint32_t u;
                float         f;
                bool          b;
                void*         p;
                Array*        arr;
                Object*       obj;
                const char*   str;
            } data; // 04

            Variable() noexcept : TypeInfo{ kNone } { data.u = 0; }
            ~Variable() noexcept { Destroy(); }

            void Destroy() noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = void(__thiscall*)(Variable*);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptVariable_Destroy))(this);
#endif
            }

            void Assign(const Variable& a_src) noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = void(__thiscall*)(Variable*, const Variable&);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptVariable_Assign))(this, a_src);
#else
                type = a_src.type;
                data = a_src.data;
#endif
            }

            void SetNone() noexcept { Destroy(); type = kNone; data.u = 0; }
            void SetInt(std::int32_t a_v) noexcept { SetNone(); type = kInt; data.i = a_v; }
            void SetUInt(std::uint32_t a_v) noexcept { SetNone(); type = kInt; data.u = a_v; }
            void SetFloat(float a_v) noexcept { SetNone(); type = kFloat; data.f = a_v; }
            void SetBool(bool a_v) noexcept { SetNone(); type = kBool; data.b = a_v; }

            void SetString(const BSFixedString& a_str) noexcept
            {
                SetNone();
                type = kString;
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = BSFixedString*(__thiscall*)(BSFixedString*, const BSFixedString&);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BSFixedString_CtorCopy))(
                    reinterpret_cast<BSFixedString*>(&data.str), a_str);
#else
                data.str = a_str.c_str();
#endif
            }

            void SetObject(Object* a_obj, VMTypeID a_objTypeID) noexcept
            {
                SetNone();
                type = a_objTypeID;
                data.obj = a_obj;
                if (a_obj) {
                    a_obj->IncRef();
                }
            }

            void SetArray(Array* a_arr, VMTypeID a_arrTypeID) noexcept;

            Object* GetObject() const noexcept { return IsObject() ? data.obj : nullptr; }
            Array*  GetArray() const noexcept { return IsArray() ? data.arr : nullptr; }
        };
        static_assert(sizeof(Variable) == 0x08);

        struct Array : BSIntrusiveRefCounted
        {
            TypeInfo      elemType; // 04
            std::uint32_t len;      // 08
            BSSpinLock    lock;     // 0C
            // Variable data[len];  // 14

            std::uint32_t size() const noexcept { return len; }
            Variable* data() noexcept { return reinterpret_cast<Variable*>(this + 1); }
            const Variable* data() const noexcept { return reinterpret_cast<const Variable*>(this + 1); }

            void ReleaseOnZero() noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                using fn_t = void(__thiscall*)(Array*);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptArray_Dtor))(this);
                FormHeap_Free(this);
#endif
            }
        };
        static_assert(sizeof(Array) == 0x14);
        static_assert(offsetof(Array, len) == 0x08);

        inline void Variable::SetArray(Array* a_arr, VMTypeID a_arrTypeID) noexcept
        {
            SetNone();
            type = a_arrTypeID;
            data.arr = a_arr;
            if (a_arr) {
                a_arr->IncRef();
            }
        }

        // BSScrapArray-like container passed to IFunctionArguments::operator()
        // TESV.exe 1.9.32.0 BSScript::BSScrapArray<Variable> ABI (0x10 bytes)
        struct BSScrapVariableArray
        {
            void*         allocator; // 00 (ScrapHeap*)
            Variable*     entries;   // 04
            std::uint32_t capacity;  // 08
            std::uint32_t count;     // 0C

            void resize(std::uint32_t a_newSize)
            {
                if (a_newSize <= capacity) {
                    count = a_newSize;
                    return;
                }
                // Use FormHeap fallback if allocator is null; TESV calls resize internally via VM
                auto* newBuf = static_cast<Variable*>(FormHeap_Allocate(sizeof(Variable) * a_newSize));
                for (std::uint32_t i = 0; i < a_newSize; ++i) {
                    new (&newBuf[i]) Variable();
                }
                for (std::uint32_t i = 0; i < count; ++i) {
                    newBuf[i].Assign(entries[i]);
                }
                if (entries && !allocator) {
                    for (std::uint32_t i = 0; i < count; ++i) {
                        entries[i].Destroy();
                    }
                    FormHeap_Free(entries);
                }
                entries = newBuf;
                capacity = a_newSize;
                count = a_newSize;
            }
        };

        // Matches TESV.exe BSScript::IFunctionArguments vtable layout
        struct IFunctionArguments
        {
            virtual ~IFunctionArguments() = default;
            virtual bool operator()(BSScrapVariableArray& a_dst) const = 0;
        };

        struct IForEachScriptObjectFunctor
        {
            virtual ~IForEachScriptObjectFunctor() = default;
            virtual std::uint32_t Visit(Object* a_object, bool a_conditional) = 0; // 0 = stop, 1 = continue
        };

        struct Stack
        {
            std::uint32_t GetOffset(StackFrame* a_frame) noexcept
            {
#ifdef PO3_PE_UNIT_TESTS
                (void)a_frame;
                return 0;
#else
                using fn_t = std::uint32_t(__thiscall*)(Stack*, StackFrame*);
                return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptStack_GetOffset))(this, a_frame);
#endif
            }

            Variable* Get(StackFrame* a_frame, std::uint32_t a_idx, std::uint32_t a_offset) noexcept
            {
#ifdef PO3_PE_UNIT_TESTS
                (void)a_frame; (void)a_idx; (void)a_offset;
                return nullptr;
#else
                using fn_t = Variable*(__thiscall*)(Stack*, StackFrame*, std::uint32_t, std::uint32_t);
                return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::BSScriptStack_Get))(this, a_frame, a_idx, a_offset);
#endif
            }
        };

        struct StackFrame
        {
            Stack*        stack;     // 00
            std::uint32_t unk04;     // 04
            std::uint32_t unk08;     // 08
            std::uint32_t unk0C;     // 0C
            std::uint32_t unk10;     // 10
            std::uint32_t unk14;     // 14
            std::uint32_t stackID;   // 18 (verified via Stack* -> stackID at Stack+0x14 if needed)
        };

        namespace Internal
        {
            class VirtualMachine;
        }

        struct IFunction : BSIntrusiveRefCounted
        {
            virtual ~IFunction() = default;                                                                                        // 00
            virtual const BSFixedString& GetName() const = 0;                                                                      // 01
            virtual const BSFixedString& GetScriptName() const = 0;                                                                // 02
            virtual const BSFixedString& GetStateName() const = 0;                                                                 // 03
            virtual void GetReturnType(TypeInfo& a_dst) const = 0;                                                                 // 04
            virtual std::uint32_t GetNumParams() const = 0;                                                                        // 05
            virtual TypeInfo& GetParam(std::uint32_t a_idx, BSFixedString& a_nameOut, TypeInfo& a_typeOut) const = 0;              // 06
            virtual std::uint32_t GetNumParams2() const = 0;                                                                       // 07
            virtual bool IsNative() const = 0;                                                                                     // 08
            virtual bool IsStatic() const = 0;                                                                                     // 09
            virtual bool IsEvent() const = 0;                                                                                      // 0A
            virtual std::uint32_t Unk_0B() = 0;                                                                                    // 0B
            virtual std::uint32_t GetUnk24() const = 0;                                                                            // 0C
            virtual const BSFixedString& GetStr28() const = 0;                                                                     // 0D
            virtual void Unk_0E(std::uint32_t a_unk) = 0;                                                                          // 0E
            virtual std::uint32_t Invoke(void* a_stackPtr, std::uint32_t a_unk1, Internal::VirtualMachine* a_vm, std::uint32_t a_unk3) = 0; // 0F
            virtual const BSFixedString& GetSource() const = 0;                                                                    // 10
            virtual bool Unk_11(std::uint32_t a_unk0, std::uint32_t* a_unk1) = 0;                                                  // 11
            virtual bool GetParamName(std::uint32_t a_idx, BSFixedString& a_out) const = 0;                                        // 12
            virtual bool GetUnk21() const = 0;                                                                                     // 13
            virtual void SetUnk21(bool a_arg) = 0;                                                                                 // 14
        };
#ifndef PO3_PE_UNIT_TESTS
        static_assert(sizeof(IFunction) == 0x08);
#endif

        class NativeFunctionBase : public IFunction
        {
        public:
            struct ParamInfo
            {
                struct Entry
                {
                    BSFixedString name; // 00
                    VMTypeID      type; // 04
                };
                Entry*        data{ nullptr };     // 00
                std::uint16_t numParams{ 0 };      // 04
                std::uint16_t realNumParams{ 0 };  // 06
            };

            NativeFunctionBase(const char* a_fnName, const char* a_className, bool a_isStatic, std::uint32_t a_numParams) noexcept;
            ~NativeFunctionBase() override;

            const BSFixedString& GetName() const override { return m_fnName; }
            const BSFixedString& GetScriptName() const override { return m_scriptName; }
            const BSFixedString& GetStateName() const override { return m_stateName; }
            void GetReturnType(TypeInfo& a_dst) const override { a_dst.type = m_retnType; }
            std::uint32_t GetNumParams() const override { return m_params.realNumParams; }
            TypeInfo& GetParam(std::uint32_t a_idx, BSFixedString& a_nameOut, TypeInfo& a_typeOut) const override;
            std::uint32_t GetNumParams2() const override { return m_params.realNumParams; }
            bool IsNative() const override { return true; }
            bool IsStatic() const override { return m_isStatic; }
            bool IsEvent() const override { return false; }
            std::uint32_t Unk_0B() override { return 0; }
            std::uint32_t GetUnk24() const override { return 0; }
            const BSFixedString& GetStr28() const override { return m_unk28; }
            void Unk_0E(std::uint32_t) override {}
            std::uint32_t Invoke(void* a_stackPtr, std::uint32_t a_unk1, Internal::VirtualMachine* a_vm, std::uint32_t a_unk3) override;
            const BSFixedString& GetSource() const override;
            bool Unk_11(std::uint32_t, std::uint32_t*) override { return false; }
            bool GetParamName(std::uint32_t a_idx, BSFixedString& a_out) const override;
            bool GetUnk21() const override { return m_isCallableFromTasklet; }
            void SetUnk21(bool a_arg) override { m_isCallableFromTasklet = a_arg; }

            virtual bool HasCallback() const = 0;                                                                                       // 15
            virtual bool Run(Variable* a_baseValue, Internal::VirtualMachine* a_vm, VMStackID a_stackID, Variable* a_resultValue, StackFrame* a_frame) = 0; // 16

            static void* operator new(std::size_t a_sz) { return FormHeap_Allocate(a_sz); }
            static void  operator delete(void* a_ptr) { FormHeap_Free(a_ptr); }

        protected:
            BSFixedString m_fnName;                 // 08
            BSFixedString m_scriptName;             // 0C
            BSFixedString m_stateName;              // 10
            VMTypeID      m_retnType{ 0 };          // 14
            ParamInfo     m_params;                 // 18
            bool          m_isStatic{ false };      // 20
            bool          m_isCallableFromTasklet{ false }; // 21
            bool          m_isLatent{ false };      // 22
            std::uint8_t  m_pad23{ 0 };             // 23
            std::uint32_t m_flags{ 0 };             // 24
            BSFixedString m_unk28;                  // 28

            static void VerifyLayout() noexcept
            {
#ifndef PO3_PE_UNIT_TESTS
                static_assert(sizeof(NativeFunctionBase) == 0x2C);
                static_assert(offsetof(NativeFunctionBase, m_params) == 0x18);
                static_assert(offsetof(NativeFunctionBase, m_isStatic) == 0x20);
#endif
            }
        };

        // Forward decls of type packing/unpacking
        namespace Internal
        {
            class VirtualMachine;
        }

        VMTypeID GetTypeIDFromFormTypeID(std::uint32_t a_formTypeID, Internal::VirtualMachine* a_vm) noexcept;
        void     PackHandle(Variable* a_dst, const void* a_src, std::uint32_t a_typeID, Internal::VirtualMachine* a_vm) noexcept;
        void*    UnpackHandle(const Variable* a_src, std::uint32_t a_typeID) noexcept;

        namespace Internal
        {
            // TESV.exe 1.9.32.0 VMState (verified against libSkyrim VMState.h)
            class VirtualMachine
            {
            public:
                using Severity = ErrorLogger::Severity;

                enum : std::uint32_t
                {
                    kFunctionFlag_NoWait = 0x01
                };

                static VirtualMachine* GetSingleton() noexcept;

                void TraceStack(const char* a_msg, VMStackID a_stackID, ErrorLogger::Severity a_severity = ErrorLogger::Severity::kError) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = void(__thiscall*)(VirtualMachine*, const char*, std::uint32_t, std::uint32_t);
                    CallVFunc<fn_t>(0x02)(this, a_msg ? a_msg : "", a_stackID, static_cast<std::uint32_t>(a_severity));
#else
                    (void)a_msg; (void)a_stackID; (void)a_severity;
#endif
                }

                void TraceForm(const TESForm* a_form, const char* a_msg, VMStackID a_stackID, ErrorLogger::Severity a_severity = ErrorLogger::Severity::kError) noexcept;

                void RegisterForm(std::uint32_t a_typeID, const char* a_papyrusClassName) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = void(__thiscall*)(VirtualMachine*, std::uint32_t, const char*);
                    CallVFunc<fn_t>(0x08)(this, a_typeID, a_papyrusClassName);
#else
                    (void)a_typeID; (void)a_papyrusClassName;
#endif
                }

                void RegisterObjectType(std::uint32_t a_typeID, const char* a_papyrusClassName) noexcept
                {
                    RegisterForm(a_typeID, a_papyrusClassName);
                }

                template <class E>
                    requires std::is_enum_v<E>
                void RegisterObjectType(E a_typeID, const char* a_papyrusClassName) noexcept
                {
                    RegisterForm(static_cast<std::uint32_t>(a_typeID), a_papyrusClassName);
                }

                bool GetScriptObjectType(std::uint32_t a_typeID, SmartPtr<ObjectTypeInfo>& a_outClass) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = bool(__thiscall*)(VirtualMachine*, std::uint32_t, SmartPtr<ObjectTypeInfo>&);
                    return CallVFunc<fn_t>(0x0A)(this, a_typeID, a_outClass);
#else
                    (void)a_typeID; (void)a_outClass; return false;
#endif
                }

                bool GetFormTypeID(const BSFixedString& a_className, std::uint32_t& a_typeID) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = bool(__thiscall*)(VirtualMachine*, const BSFixedString&, std::uint32_t&);
                    return CallVFunc<fn_t>(0x0D)(this, a_className, a_typeID);
#else
                    (void)a_className; (void)a_typeID; return false;
#endif
                }

                bool CreateObject(const BSFixedString& a_className, SmartPtr<Object>& a_result) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = bool(__thiscall*)(VirtualMachine*, const BSFixedString&, SmartPtr<Object>&);
                    return CallVFunc<fn_t>(0x14)(this, a_className, a_result);
#else
                    (void)a_className; (void)a_result; return false;
#endif
                }

                void RegisterFunctionRaw(IFunction* a_fn) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = void(__thiscall*)(VirtualMachine*, IFunction*);
                    CallVFunc<fn_t>(0x17)(this, a_fn);
#else
                    (void)a_fn;
#endif
                }

                void SetFunctionFlags(const char* a_className, const char* a_fnName, std::uint32_t a_flags) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = void(__thiscall*)(VirtualMachine*, const char*, const char*, std::uint32_t);
                    CallVFunc<fn_t>(0x19)(this, a_className, a_fnName, a_flags);
#else
                    (void)a_className; (void)a_fnName; (void)a_flags;
#endif
                }

                void ForEachAttachedObject(VMHandle a_handle, IForEachScriptObjectFunctor* a_functor) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = void(__thiscall*)(VirtualMachine*, VMHandle, IForEachScriptObjectFunctor*);
                    CallVFunc<fn_t>(0x1A)(this, a_handle, a_functor);
#else
                    (void)a_handle; (void)a_functor;
#endif
                }

                bool FindBoundObject(VMHandle a_handle, const char* a_className, SmartPtr<Object>& a_result) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = bool(__thiscall*)(VirtualMachine*, VMHandle, const char*, SmartPtr<Object>&);
                    return CallVFunc<fn_t>(0x1B)(this, a_handle, a_className, a_result);
#else
                    (void)a_handle; (void)a_className; (void)a_result; return false;
#endif
                }

                void SendEvent(VMHandle a_handle, const BSFixedString& a_eventName, IFunctionArguments* a_args) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = void(__thiscall*)(VirtualMachine*, VMHandle, const BSFixedString&, IFunctionArguments*);
                    CallVFunc<fn_t>(0x23)(this, a_handle, a_eventName, a_args);
#else
                    (void)a_handle; (void)a_eventName; (void)a_args;
#endif
                }

                IObjectHandlePolicy* GetObjectHandlePolicy() noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = IObjectHandlePolicy*(__thiscall*)(VirtualMachine*);
                    return CallVFunc<fn_t>(0x2C)(this);
#else
                    return nullptr;
#endif
                }

                ObjectBindPolicy* GetObjectBindPolicy() noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = ObjectBindPolicy*(__thiscall*)(VirtualMachine*);
                    return CallVFunc<fn_t>(0x2E)(this);
#else
                    return nullptr;
#endif
                }

                bool AllocateArray(const VMTypeID& a_elemTypeID, std::uint32_t a_size, SmartPtr<Array>& a_arr) noexcept
                {
#ifndef PO3_PE_UNIT_TESTS
                    using fn_t = bool(__thiscall*)(VirtualMachine*, const VMTypeID&, std::uint32_t, SmartPtr<Array>&);
                    return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::VMState_AllocateArray))(this, a_elemTypeID, a_size, a_arr);
#else
                    (void)a_elemTypeID; (void)a_size; (void)a_arr; return false;
#endif
                }

                // High-level CommonLibSSE-compatible RegisterFunction overloads (defined below after NativeFunction)
                template <class Fn>
                void RegisterFunction(std::string_view a_fnName, std::string_view a_className, Fn a_callback, bool a_isNoWait = false);

                // Safe helper to collect all attached script names on a VMHandle using vfunc 0x1A VisitScripts
                std::vector<BSFixedString> GetAttachedScriptNames(VMHandle a_handle) noexcept;

            private:
                template <class Fn>
                Fn CallVFunc(std::size_t a_idx) noexcept
                {
                    void** vtbl = *reinterpret_cast<void***>(this);
                    return reinterpret_cast<Fn>(vtbl[a_idx]);
                }
            };
        }

        using IVirtualMachine = Internal::VirtualMachine;
    }

    // =========================================================================
    // RE::reference_array<T> — in-place mutable Papyrus array wrapper
    // Unpacks into std::vector<T> for full C++20 std::ranges compatibility
    // and flushes modified elements back to BSScript::Array on destruction.
    // =========================================================================
    template <class T>
    class reference_array
    {
    public:
        using value_type = T;
        using size_type = std::size_t;
        using difference_type = std::ptrdiff_t;
        using iterator = typename std::vector<T>::iterator;
        using const_iterator = typename std::vector<T>::const_iterator;

        reference_array() noexcept = default;
        explicit reference_array(BSScript::Array* a_arr);
        reference_array(reference_array&& a_other) noexcept :
            _arr(std::move(a_other._arr)),
            _data(std::move(a_other._data))
        {}
        reference_array& operator=(reference_array&& a_other) noexcept
        {
            if (this != &a_other) {
                Flush();
                _arr = std::move(a_other._arr);
                _data = std::move(a_other._data);
            }
            return *this;
        }
        reference_array(const reference_array& a_other) :
            _arr(),
            _data(a_other._data)
        {}
        ~reference_array() { Flush(); }

        std::size_t    size() const noexcept { return _data.size(); }
        bool           empty() const noexcept { return _data.empty(); }
        T&             operator[](std::size_t a_idx) noexcept { return _data[a_idx]; }
        const T&       operator[](std::size_t a_idx) const noexcept { return _data[a_idx]; }
        iterator       begin() noexcept { return _data.begin(); }
        iterator       end() noexcept { return _data.end(); }
        const_iterator begin() const noexcept { return _data.begin(); }
        const_iterator end() const noexcept { return _data.end(); }
        const_iterator cbegin() const noexcept { return _data.cbegin(); }
        const_iterator cend() const noexcept { return _data.cend(); }

        operator std::vector<T>() const { return _data; }

    private:
        void Flush() noexcept;

        BSScript::SmartPtr<BSScript::Array> _arr;
        std::vector<T>                      _data;
    };

    namespace BSScript
    {
        template <class T> struct is_std_vector : std::false_type {};
        template <class T> struct is_std_vector<std::vector<T>> : std::true_type {};
        template <class T> struct is_ref_array : std::false_type {};
        template <class T> struct is_ref_array<RE::reference_array<T>> : std::true_type {};

        template <class T> struct array_elem { using type = void; };
        template <class T> struct array_elem<std::vector<T>> { using type = T; };
        template <class T> struct array_elem<RE::reference_array<T>> { using type = T; };

        template <class T>
        VMTypeID GetVMTypeID(Internal::VirtualMachine* a_vm) noexcept
        {
            using U = std::remove_cvref_t<T>;
            if constexpr (std::is_void_v<U>) {
                return TypeInfo::kNone;
            } else if constexpr (std::is_same_v<U, bool>) {
                return TypeInfo::kBool;
            } else if constexpr (std::is_same_v<U, std::int32_t> || std::is_same_v<U, std::uint32_t> || std::is_enum_v<U>) {
                return TypeInfo::kInt;
            } else if constexpr (std::is_same_v<U, float>) {
                return TypeInfo::kFloat;
            } else if constexpr (std::is_same_v<U, BSFixedString> || std::is_same_v<U, std::string> || std::is_same_v<U, std::string_view>) {
                return TypeInfo::kString;
            } else if constexpr (is_std_vector<U>::value || is_ref_array<U>::value) {
                using Elem = std::remove_cvref_t<typename array_elem<U>::type>;
                if constexpr (std::is_pointer_v<Elem>) {
                    return GetVMTypeID<Elem>(a_vm) + 1u;
                } else {
                    return GetVMTypeID<Elem>(a_vm) + 10u;
                }
            } else if constexpr (std::is_pointer_v<U>) {
                using Pointee = std::remove_cv_t<std::remove_pointer_t<U>>;
                return GetTypeIDFromFormTypeID(RE::PapyrusTypeID<Pointee>::value, a_vm);
            } else {
                static_assert(!std::is_same_v<U, U>, "Unsupported Papyrus VM type");
                return TypeInfo::kNone;
            }
        }

        template <class T>
        void PackVMValue(Variable* a_dst, const T& a_src, Internal::VirtualMachine* a_vm) noexcept
        {
            using U = std::remove_cvref_t<T>;
            if constexpr (std::is_same_v<U, bool>) {
                a_dst->SetBool(a_src);
            } else if constexpr (std::is_same_v<U, std::int32_t>) {
                a_dst->SetInt(a_src);
            } else if constexpr (std::is_same_v<U, std::uint32_t>) {
                a_dst->SetUInt(a_src);
            } else if constexpr (std::is_enum_v<U>) {
                a_dst->SetInt(static_cast<std::int32_t>(a_src));
            } else if constexpr (std::is_same_v<U, float>) {
                a_dst->SetFloat(a_src);
            } else if constexpr (std::is_same_v<U, BSFixedString>) {
                a_dst->SetString(a_src);
            } else if constexpr (std::is_same_v<U, std::string> || std::is_same_v<U, std::string_view>) {
                BSFixedString fs(a_src);
                a_dst->SetString(fs);
            } else if constexpr (is_std_vector<U>::value) {
                using Elem = typename U::value_type;
                a_dst->SetNone();
                if (!a_vm) {
                    return;
                }
                const VMTypeID elemTypeID = GetVMTypeID<Elem>(a_vm);
                const VMTypeID arrTypeID = GetVMTypeID<U>(a_vm);
                SmartPtr<Array> arr;
                if (a_vm->AllocateArray(elemTypeID, static_cast<std::uint32_t>(a_src.size()), arr) && arr) {
                    Variable* elems = arr->data();
                    for (std::uint32_t i = 0; i < arr->size(); ++i) {
                        PackVMValue<Elem>(&elems[i], a_src[i], a_vm);
                    }
                    a_dst->SetArray(arr.get(), arrTypeID);
                }
            } else if constexpr (std::is_pointer_v<U>) {
                using Pointee = std::remove_cv_t<std::remove_pointer_t<U>>;
                PackHandle(a_dst, a_src, RE::PapyrusTypeID<Pointee>::value, a_vm);
            } else {
                static_assert(!std::is_same_v<U, U>, "Unsupported PackVMValue type");
            }
        }

        template <class T>
        std::remove_cvref_t<T> UnpackVMValue(const Variable* a_src) noexcept
        {
            using U = std::remove_cvref_t<T>;
            U dst{};
            if (!a_src) {
                return dst;
            }
            if constexpr (std::is_same_v<U, bool>) {
                dst = (a_src->type == TypeInfo::kBool) ? a_src->data.b : false;
            } else if constexpr (std::is_same_v<U, std::int32_t>) {
                dst = (a_src->type == TypeInfo::kInt) ? a_src->data.i : 0;
            } else if constexpr (std::is_same_v<U, std::uint32_t>) {
                dst = (a_src->type == TypeInfo::kInt) ? a_src->data.u : 0u;
            } else if constexpr (std::is_enum_v<U>) {
                dst = static_cast<U>((a_src->type == TypeInfo::kInt) ? a_src->data.i : 0);
            } else if constexpr (std::is_same_v<U, float>) {
                dst = (a_src->type == TypeInfo::kFloat) ? a_src->data.f : 0.0f;
            } else if constexpr (std::is_same_v<U, BSFixedString>) {
                if (a_src->type == TypeInfo::kString && a_src->data.str) {
                    dst = a_src->data.str;
                }
            } else if constexpr (std::is_same_v<U, std::string>) {
                if (a_src->type == TypeInfo::kString && a_src->data.str) {
                    dst = a_src->data.str;
                }
            } else if constexpr (std::is_same_v<U, std::string_view>) {
                if (a_src->type == TypeInfo::kString && a_src->data.str) {
                    dst = a_src->data.str;
                }
            } else if constexpr (is_ref_array<U>::value) {
                dst = U(a_src->GetArray());
            } else if constexpr (is_std_vector<U>::value) {
                using Elem = typename U::value_type;
                if (const Array* arr = a_src->GetArray(); arr && arr->size() > 0) {
                    dst.reserve(arr->size());
                    const Variable* elems = arr->data();
                    for (std::uint32_t i = 0; i < arr->size(); ++i) {
                        dst.push_back(UnpackVMValue<Elem>(&elems[i]));
                    }
                }
            } else if constexpr (std::is_pointer_v<U>) {
                using Pointee = std::remove_cv_t<std::remove_pointer_t<U>>;
                dst = reinterpret_cast<U>(UnpackHandle(a_src, RE::PapyrusTypeID<Pointee>::value));
            } else {
                static_assert(!std::is_same_v<U, U>, "Unsupported UnpackVMValue type");
            }
            return dst;
        }

        // Typed IFunctionArguments wrapper for SendEvent
        template <class... Args>
        class FunctionArguments final : public IFunctionArguments
        {
        public:
            explicit FunctionArguments(Args... a_args) :
                _args(std::move(a_args)...)
            {}

            bool operator()(BSScrapVariableArray& a_dst) const override
            {
                auto* vm = Internal::VirtualMachine::GetSingleton();
                if (!vm) {
                    return false;
                }
                a_dst.resize(static_cast<std::uint32_t>(sizeof...(Args)));
                PackAll(a_dst, vm, std::index_sequence_for<Args...>{});
                return true;
            }

        private:
            template <std::size_t... Is>
            void PackAll(BSScrapVariableArray& a_dst, Internal::VirtualMachine* a_vm, std::index_sequence<Is...>) const
            {
                (PackVMValue(&a_dst.entries[Is], std::get<Is>(_args), a_vm), ...);
            }

            std::tuple<std::decay_t<Args>...> _args;
        };

        // NativeFunction template supporting both (VM*, StackID, Base*, Args...) and (Base*, Args...)
        template <bool HasVMArgs, class Ret, class Base, class... Args>
        class NativeFunction final : public NativeFunctionBase
        {
        public:
            using CallbackT = std::conditional_t<
                HasVMArgs,
                Ret (*)(Internal::VirtualMachine*, VMStackID, Base*, Args...),
                Ret (*)(Base*, Args...)>;

            NativeFunction(const char* a_fnName, const char* a_className, CallbackT a_cb, Internal::VirtualMachine* a_vm) :
                NativeFunctionBase(a_fnName, a_className, std::is_same_v<std::remove_cv_t<Base>, RE::StaticFunctionTag>, static_cast<std::uint32_t>(sizeof...(Args))),
                _callback(a_cb)
            {
                m_retnType = GetVMTypeID<Ret>(a_vm);
                if constexpr (sizeof...(Args) > 0) {
                    InitParams(a_vm, std::index_sequence_for<Args...>{});
                }
            }

            bool HasCallback() const override { return _callback != nullptr; }

            bool Run(Variable* a_baseValue, Internal::VirtualMachine* a_vm, VMStackID a_stackID, Variable* a_resultValue, StackFrame* a_frame) override
            {
                Base* base = nullptr;
                if constexpr (!std::is_same_v<std::remove_cv_t<Base>, RE::StaticFunctionTag>) {
                    base = UnpackVMValue<Base*>(a_baseValue);
                    if (!base) {
                        return false;
                    }
                }

                const std::uint32_t offset = (a_frame && a_frame->stack) ? a_frame->stack->GetOffset(a_frame) : 0u;
                return InvokeImpl(a_vm, a_stackID, base, a_resultValue, a_frame, offset, std::index_sequence_for<Args...>{});
            }

        private:
            template <std::size_t... Is>
            void InitParams(Internal::VirtualMachine* a_vm, std::index_sequence<Is...>)
            {
                ((m_params.data[Is].type = GetVMTypeID<std::tuple_element_t<Is, std::tuple<Args...>>>(a_vm)), ...);
            }

            template <std::size_t... Is>
            bool InvokeImpl(
                Internal::VirtualMachine* a_vm,
                VMStackID                 a_stackID,
                Base*                     a_base,
                Variable*                 a_resultValue,
                StackFrame*               a_frame,
                std::uint32_t             a_offset,
                std::index_sequence<Is...>)
            {
                std::tuple<std::remove_cvref_t<Args>...> unpacked{
                    UnpackVMValue<std::tuple_element_t<Is, std::tuple<Args...>>>(
                        (a_frame && a_frame->stack) ? a_frame->stack->Get(a_frame, static_cast<std::uint32_t>(Is), a_offset) : nullptr)...
                };

                if constexpr (std::is_void_v<Ret>) {
                    if constexpr (HasVMArgs) {
                        _callback(a_vm, a_stackID, a_base, std::get<Is>(unpacked)...);
                    } else {
                        _callback(a_base, std::get<Is>(unpacked)...);
                    }
                    if (a_resultValue) {
                        a_resultValue->SetNone();
                    }
                } else {
                    Ret result = [&]() -> Ret {
                        if constexpr (HasVMArgs) {
                            return _callback(a_vm, a_stackID, a_base, std::get<Is>(unpacked)...);
                        } else {
                            return _callback(a_base, std::get<Is>(unpacked)...);
                        }
                    }();
                    if (a_resultValue) {
                        PackVMValue<Ret>(a_resultValue, result, a_vm);
                    }
                }
                return true;
            }

            CallbackT _callback;
        };

        template <class Fn>
        struct FunctionBinder;

        template <class Ret, class Base, class... Args>
        struct FunctionBinder<Ret (*)(Internal::VirtualMachine*, VMStackID, Base*, Args...)>
        {
            static NativeFunctionBase* Create(const char* a_fnName, const char* a_className, Ret (*a_cb)(Internal::VirtualMachine*, VMStackID, Base*, Args...), Internal::VirtualMachine* a_vm)
            {
                return new NativeFunction<true, Ret, Base, Args...>(a_fnName, a_className, a_cb, a_vm);
            }
        };

        template <class Ret, class Base, class... Args>
        struct FunctionBinder<Ret (*)(Base*, Args...)>
        {
            static NativeFunctionBase* Create(const char* a_fnName, const char* a_className, Ret (*a_cb)(Base*, Args...), Internal::VirtualMachine* a_vm)
            {
                return new NativeFunction<false, Ret, Base, Args...>(a_fnName, a_className, a_cb, a_vm);
            }
        };

        namespace Internal
        {
            template <class Fn>
            void VirtualMachine::RegisterFunction(std::string_view a_fnName, std::string_view a_className, Fn a_callback, bool a_isNoWait)
            {
                std::string fnStr(a_fnName);
                std::string clsStr(a_className);
                auto* native = FunctionBinder<Fn>::Create(fnStr.c_str(), clsStr.c_str(), a_callback, this);
                RegisterFunctionRaw(native);
                if (a_isNoWait) {
                    SetFunctionFlags(clsStr.c_str(), fnStr.c_str(), kFunctionFlag_NoWait);
                }
            }
        }
    }

    // Complete reference_array<T> unpack/flush methods
    template <class T>
    reference_array<T>::reference_array(BSScript::Array* a_arr) :
        _arr(a_arr)
    {
        if (_arr && _arr->size() > 0) {
            const auto n = _arr->size();
            _data.reserve(n);
            const auto* elems = _arr->data();
            for (std::uint32_t i = 0; i < n; ++i) {
                _data.push_back(BSScript::UnpackVMValue<T>(&elems[i]));
            }
        }
    }

    template <class T>
    void reference_array<T>::Flush() noexcept
    {
        if (!_arr || _data.empty()) {
            return;
        }
        if (auto* vm = BSScript::Internal::VirtualMachine::GetSingleton()) {
            const auto n = std::min<std::size_t>(_data.size(), _arr->size());
            auto* elems = _arr->data();
            for (std::size_t i = 0; i < n; ++i) {
                BSScript::PackVMValue<T>(&elems[i], _data[i], vm);
            }
        }
    }

    template <class... Args>
    inline BSScript::IFunctionArguments* MakeFunctionArguments(Args&&... a_args)
    {
        return new BSScript::FunctionArguments<std::decay_t<Args>...>(std::forward<Args>(a_args)...);
    }

    namespace literals
    {
        inline BSFixedString operator""_bs(const char* a_str, std::size_t a_len)
        {
            return BSFixedString(std::string_view(a_str, a_len));
        }
    }
}
