#include "PCH.h"

#include "Papyrus/Util/ConditionParser.h"
#include "Papyrus/Util/Graphics/Graphics.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace
{
    int g_failures = 0;

#define CHECK(expr)                                                                 \
    do {                                                                            \
        if (!(expr)) {                                                              \
            std::fprintf(stderr, "[FAIL] %s:%d: %s\n", __FILE__, __LINE__, #expr);  \
            ++g_failures;                                                           \
        }                                                                           \
    } while (0)

    void TestLEABIStructsAndTypeIDs()
    {
        static_assert(sizeof(void*) == 4, "Must be 32-bit x86 (Win32)");
        static_assert(sizeof(RE::TESForm) == 0x14);
        static_assert(sizeof(RE::TESObjectREFR) == 0x54);
        static_assert(sizeof(RE::Actor) == 0x19C);
        static_assert(sizeof(RE::PlayerCharacter) == 0x72C);
        static_assert(sizeof(RE::TESObjectCELL) == 0x90);
        static_assert(sizeof(RE::TESWorldSpace) == 0x1D8);
        static_assert(sizeof(RE::TESWeather) == 0x760);
        static_assert(sizeof(RE::BGSExplosion) == 0x88);
        static_assert(sizeof(RE::BGSIdleCollection) == 0x10);
        static_assert(sizeof(RE::BGSBaseAlias) == 0x18);
        static_assert(sizeof(RE::ActiveEffect) == 0x64);
        static_assert(sizeof(RE::NiObjectNET) == 0x18);
        static_assert(sizeof(RE::NiAVObject) == 0xA8);
        static_assert(sizeof(RE::NiNode) == 0xB8);
        static_assert(sizeof(RE::BSFadeNode) == 0xE4);
        static_assert(sizeof(RE::BSShaderTextureSet) == 0x2C);
        static_assert(sizeof(RE::BSLightingShaderMaterialBase) == 0x70);
        static_assert(sizeof(RE::hkpMotion) == 0x120);
        static_assert(sizeof(RE::hkpWorldObject) == 0x8C);
        static_assert(sizeof(RE::hkpEntity) == 0x21C);
        static_assert(sizeof(RE::hkpRigidBody) == 0x220);
        static_assert(offsetof(RE::hkpWorld, gravity) == 0x30);
        static_assert(offsetof(RE::BipedAnim, objects) == 0x08);
        static_assert(offsetof(RE::BipedAnim, actorRef) == 0xA88);
        static_assert(sizeof(RE::NavMesh) == 0xB4);
        static_assert(offsetof(RE::TESWorldSpace, northRotation) == 0x1D0);
        static_assert(offsetof(RE::TESObjectCELL, worldSpace) == 0x84);
        static_assert(offsetof(RE::Actor, editorLocCoord) == 0xB4);
        static_assert(offsetof(RE::Actor, combatController) == 0xD8);
        static_assert(offsetof(RE::Actor, actorWeightData) == 0x188);
        static_assert(offsetof(RE::MiddleHighProcessData, alphaMult) == 0x1B4);
        static_assert(offsetof(RE::MiddleHighProcessData, scriptRefractPower) == 0x1B8);
        static_assert(offsetof(RE::MiddleHighProcessData, soulTrapped) == 0x209);
        static_assert(offsetof(RE::MiddleHighProcessData, inDeferredKill) == 0x216);

        // Verified Skyrim LE Papyrus VMTypeIDs (differ from SSE by -3)
        static_assert(RE::PapyrusTypeID<RE::BGSBaseAlias>::value == 136u);
        static_assert(RE::PapyrusTypeID<RE::BGSRefAlias>::value == 137u);
        static_assert(RE::PapyrusTypeID<RE::BGSLocAlias>::value == 138u);
        static_assert(RE::PapyrusTypeID<RE::ActiveEffect>::value == 139u);
        static_assert(RE::BGSBaseAlias::VMTYPEID == 136u);
        static_assert(RE::BGSRefAlias::VMTYPEID == 137u);
        static_assert(RE::ActiveEffect::VMTYPEID == 139u);

        CHECK(RE::FormTypeToString(RE::FormType::ActorCharacter) == "ACHR");
        CHECK(RE::StringToFormType("weap") == RE::FormType::Weapon);
        std::puts("[PASS] TestLEABIStructsAndTypeIDs");
    }

    using AddFn = int(__cdecl*)(int, int);
    AddFn g_origAdd = nullptr;

    int __cdecl DetourAdd(int a, int b)
    {
        return g_origAdd(a, b) + 100;
    }

    struct MockVObj
    {
        void** vtbl;
    };

    int __fastcall VFuncOrig(MockVObj*, void*, int x) { return x * 2; }
    int __fastcall VFuncHook(MockVObj*, void*, int x) { return x * 3; }

    void TestX86Detour()
    {
        // DecodeInstructionLength32 checks on standard 32-bit x86 instructions
        const std::uint8_t pushEbp[] = { 0x55 };
        const std::uint8_t movEbpEsp[] = { 0x8B, 0xEC };
        const std::uint8_t subEspImm8[] = { 0x83, 0xEC, 0x18 };
        const std::uint8_t pushImm32[] = { 0x68, 0x11, 0x22, 0x33, 0x44 };
        const std::uint8_t callRel32[] = { 0xE8, 0x00, 0x00, 0x00, 0x00 };
        const std::uint8_t movEaxMoffs[] = { 0xA1, 0x78, 0x56, 0x34, 0x12 };

        CHECK(X86Detour::DecodeInstructionLength32(pushEbp) == 1);
        CHECK(X86Detour::DecodeInstructionLength32(movEbpEsp) == 2);
        CHECK(X86Detour::DecodeInstructionLength32(subEspImm8) == 3);
        CHECK(X86Detour::DecodeInstructionLength32(pushImm32) == 5);
        CHECK(X86Detour::DecodeInstructionLength32(callRel32) == 5);
        CHECK(X86Detour::DecodeInstructionLength32(movEaxMoffs) == 5);

        // Live RWX 32-bit function prologue hook test:
        //   55             push ebp
        //   8B EC          mov  ebp, esp
        //   8B 45 08       mov  eax, [ebp+8]
        //   03 45 0C       add  eax, [ebp+0Ch]
        //   5D             pop  ebp
        //   C3             ret
        auto* code = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        CHECK(code != nullptr);
        if (code) {
            const std::uint8_t fnBytes[] = {
                0x55,
                0x8B, 0xEC,
                0x8B, 0x45, 0x08,
                0x03, 0x45, 0x0C,
                0x5D,
                0xC3
            };
            std::memcpy(code, fnBytes, sizeof(fnBytes));
            auto fn = reinterpret_cast<AddFn>(code);
            CHECK(fn(7, 5) == 12);

            auto tramp = X86Detour::HookPrologueAuto(reinterpret_cast<std::uintptr_t>(code),
                                                     reinterpret_cast<std::uintptr_t>(&DetourAdd));
            CHECK(tramp != 0);
            g_origAdd = reinterpret_cast<AddFn>(tramp);
            CHECK(fn(7, 5) == 112);
            VirtualFree(code, 0, MEM_RELEASE);
        }

        // WriteVTable test
        void* vtbl[2] = { reinterpret_cast<void*>(&VFuncOrig), nullptr };
        MockVObj obj{ vtbl };
        using vfn_t = int(__fastcall*)(MockVObj*, void*, int);
        CHECK(reinterpret_cast<vfn_t>(obj.vtbl[0])(&obj, nullptr, 10) == 20);
        auto oldFn = X86Detour::WriteVTable(reinterpret_cast<std::uintptr_t>(vtbl), 0,
                                            reinterpret_cast<std::uintptr_t>(&VFuncHook));
        CHECK(oldFn == reinterpret_cast<std::uintptr_t>(&VFuncOrig));
        CHECK(reinterpret_cast<vfn_t>(obj.vtbl[0])(&obj, nullptr, 10) == 30);

        std::puts("[PASS] TestX86Detour");
    }

    void TestColorAndMaterials()
    {
        CHECK(GRAPHICS::MATERIAL::get_material(RE::MATERIAL_ID::kStone) == "Stone"sv);
        CHECK(GRAPHICS::MATERIAL::get_material("Water") == RE::MATERIAL_ID::kWater);
        CHECK(GRAPHICS::MATERIAL::get_material("NonExistentMaterial") == RE::MATERIAL_ID::kNone);
        CHECK(RE::MaterialIDToString(RE::MATERIAL_ID::kWood) == "Wood"sv);

        RE::Color c(0x12, 0x34, 0x56, 0xFF);
        CHECK(c[0] == 0x12 && c[1] == 0x34 && c[2] == 0x56 && c[3] == 0xFF);
        CHECK(c.ToInt() == 0x123456u);

        RE::NiColor nc(0x123456);
        CHECK(nc.ToHex() == "123456");

        auto mixed = RE::ColorUtil::Mix(RE::NiColor(1.0f, 0.0f, 0.0f), RE::NiColor(0.0f, 1.0f, 0.0f), 0.5f);
        CHECK(mixed.red > 0.6f && mixed.green > 0.6f && mixed.blue == 0.0f);

        auto lum = RE::ColorUtil::CalcLuminance(RE::NiColor(1.0f, 1.0f, 1.0f));
        CHECK(std::fabs(lum - 1.0f) < 0.001f);

        std::puts("[PASS] TestColorAndMaterials");
    }

    void TestConditionParser()
    {
        std::vector<std::string> condStrings = {
            "Subject | GetLevel | NONE | NONE | >= | 10.0 | AND",
            "Subject | IsSneaking | NONE | NONE | == | 1.0 | OR"
        };

        auto items = CONDITION::ParseConditionList(condStrings);
        CHECK(items.size() == 2);
        if (items.size() == 2) {
            CHECK(items[0].functionData.function == RE::FUNCTION_DATA::FunctionID::kGetLevel);
            CHECK(items[0].flags.opCode == RE::CONDITION_ITEM_DATA::OpCode::kGreaterThanOrEqualTo);
            CHECK(std::fabs(items[0].comparisonValue.f - 10.0f) < 0.001f);
            CHECK(!items[0].flags.isOR);

            CHECK(items[1].functionData.function == RE::FUNCTION_DATA::FunctionID::kIsSneaking);
            CHECK(items[1].flags.opCode == RE::CONDITION_ITEM_DATA::OpCode::kEqualTo);
            CHECK(std::fabs(items[1].comparisonValue.f - 1.0f) < 0.001f);
            CHECK(items[1].flags.isOR);
        }

        class MockEditorIDForm : public RE::TESForm
        {
        public:
            const char* GetFormEditorID() const override { return "MockTestForm"; }
        };

        MockEditorIDForm mockForm;
        mockForm.formID = 0x00012EB7u;
        CHECK(editorID::get_editorID(nullptr).empty());
        CHECK(editorID::get_editorID(&mockForm) == "MockTestForm");

        RE::TESConditionItem condItem{};
        condItem.data.functionData.function = RE::FUNCTION_DATA::FunctionID::kGetIsID;
        condItem.data.functionData.params[0] = &mockForm;
        condItem.data.flags.opCode = RE::CONDITION_ITEM_DATA::OpCode::kEqualTo;
        condItem.data.comparisonValue.f = 1.0f;
        RE::TESCondition condList{};
        condList.head = &condItem;
        auto built = CONDITION::BuildConditionList(&condList);
        CHECK(built.size() == 1);
        if (built.size() == 1) {
            CHECK(built[0].find("MockTestForm") != std::string::npos);
        }

        std::puts("[PASS] TestConditionParser");
    }

    // In-memory mock SKSE serialization buffer to verify SerializationInterface read/write
    struct MockSerBuffer
    {
        std::vector<std::uint8_t> bytes;
        std::size_t               readPos{ 0 };
        std::uint32_t             lastType{ 0 };
        std::uint32_t             lastVersion{ 0 };
    };
    MockSerBuffer g_serBuf;

    bool MockOpenRecord(std::uint32_t a_type, std::uint32_t a_ver)
    {
        g_serBuf.bytes.clear();
        g_serBuf.readPos = 0;
        g_serBuf.lastType = a_type;
        g_serBuf.lastVersion = a_ver;
        return true;
    }

    bool MockWriteRecordData(const void* a_buf, std::uint32_t a_len)
    {
        const auto* p = static_cast<const std::uint8_t*>(a_buf);
        g_serBuf.bytes.insert(g_serBuf.bytes.end(), p, p + a_len);
        return true;
    }

    std::uint32_t MockReadRecordData(void* a_buf, std::uint32_t a_len)
    {
        if (g_serBuf.readPos + a_len > g_serBuf.bytes.size()) {
            return 0;
        }
        std::memcpy(a_buf, g_serBuf.bytes.data() + g_serBuf.readPos, a_len);
        g_serBuf.readPos += a_len;
        return a_len;
    }

    bool MockResolveHandle(std::uint64_t a_old, std::uint64_t* a_new)
    {
        *a_new = a_old;
        return true;
    }

    bool MockResolveFormId(std::uint32_t a_old, std::uint32_t* a_new)
    {
        *a_new = a_old;
        return true;
    }

    void TestSerializationRoundTrip()
    {
        SKSE::Raw::SKSESerializationInterface raw{};
        raw.OpenRecord = &MockOpenRecord;
        raw.WriteRecordData = &MockWriteRecordData;
        raw.ReadRecordData = &MockReadRecordData;
        raw.ResolveHandle = &MockResolveHandle;
        raw.ResolveFormId = &MockResolveFormId;

        SKSE::SerializationInterface intfc(&raw);
        CHECK(intfc.OpenRecord('TEST', 1));
        const std::uint32_t magic = 0xCAFEBABEu;
        const std::string text = "po3_PapyrusExtender_LE";
        CHECK(intfc.WriteRecordData(magic));
        CHECK(intfc.WriteRecordData(static_cast<std::uint32_t>(text.size())));
        CHECK(intfc.WriteRecordData(text.data(), static_cast<std::uint32_t>(text.size())));

        std::uint32_t readMagic = 0;
        std::uint32_t readLen = 0;
        CHECK(intfc.ReadRecordData(readMagic) && readMagic == magic);
        CHECK(intfc.ReadRecordData(readLen) && readLen == text.size());
        std::string readText(readLen, '\0');
        CHECK(intfc.ReadRecordData(readText.data(), readLen) == readLen);
        CHECK(readText == text);

        RE::FormID resolvedForm = 0;
        CHECK(intfc.ResolveFormID(0x00000014u, resolvedForm) && resolvedForm == 0x00000014u);

        std::puts("[PASS] TestSerializationRoundTrip");
    }
}

int main()
{
    TestLEABIStructsAndTypeIDs();
    TestX86Detour();
    TestColorAndMaterials();
    TestConditionParser();
    TestSerializationRoundTrip();

    if (g_failures == 0) {
        std::puts("ALL po3-PapyrusExtender-LE WIN32 UNIT TESTS PASSED (5/5)");
        return 0;
    }
    std::fprintf(stderr, "UNIT TESTS FAILED: %d failure(s)\n", g_failures);
    return 1;
}
