#pragma once

#include <Windows.h>
#include <cstdint>

// Verified TESV.exe 1.9.32.0 (32-bit Skyrim LE) addresses.
// Every single address below is corroborated against SKSE 1.7.3, libSkyrim,
// skyrim-classic-re, CommonLibLE RE_DATABASE / Rosetta, and po3-LE_SKSEPlugins.
namespace LEAddr
{
    inline constexpr std::uintptr_t kImageBase = 0x00400000;

    inline std::uintptr_t GetModuleBase() noexcept
    {
        static const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(GetModuleHandleA(nullptr));
        return base ? base : kImageBase;
    }

    inline std::uintptr_t Reloc(std::uintptr_t a_va) noexcept
    {
        return (a_va - kImageBase) + GetModuleBase();
    }

    // =========================================================================
    // Memory / FormHeap / Strings / Locks
    // =========================================================================
    inline constexpr std::uintptr_t g_formHeap                = 0x01B418B0; // Heap*
    inline constexpr std::uintptr_t Fn_FormHeap_Alloc         = 0x00A48D60; // __thiscall(Heap*, uint32_t size, uint32_t align, bool alignFlag)
    inline constexpr std::uintptr_t Fn_FormHeap_Free          = 0x00A487B0; // __thiscall(Heap*, void* ptr, bool alignFlag)

    inline constexpr std::uintptr_t Fn_BSFixedString_Ctor     = 0x00A511C0; // __thiscall(BSFixedString*, const char*)
    inline constexpr std::uintptr_t Fn_BSFixedString_CtorCopy = 0x00A50D50; // __thiscall(BSFixedString*, const BSFixedString&)
    inline constexpr std::uintptr_t Fn_BSFixedString_Release  = 0x00A511B0; // __thiscall(BSFixedString*)
    inline constexpr std::uintptr_t Fn_BSFixedString_Set      = 0x00A51210; // __thiscall(BSFixedString*, const char*)
    inline constexpr std::uintptr_t Fn_BSFixedString_SetCopy  = 0x00A51280; // __thiscall(BSFixedString*, const BSFixedString&)
    inline constexpr std::uintptr_t Fn_BSString_Set           = 0x00402C00; // __thiscall(BSString*, const char*, uint32_t)
    inline constexpr std::uintptr_t Fn_BSString_CtorCStr      = 0x0063D880; // __thiscall(BSString*, const char*)
    inline constexpr std::uintptr_t Fn_BSString_GetLength     = 0x00402B20; // __thiscall(const BSString*)

    inline constexpr std::uintptr_t Fn_BSRWLock_LockWrite     = 0x00A4AF50; // __thiscall(BSReadWriteLock*)
    inline constexpr std::uintptr_t Fn_BSRWLock_UnlockWrite   = 0x00A4B100; // __thiscall(BSReadWriteLock*)
    inline constexpr std::uintptr_t Fn_BSSpinLock_Lock        = 0x00401710; // __thiscall(BSSpinLock*, const char*)

    // =========================================================================
    // Core Singletons & Globals (verified SKSE 1.7.3 / libSkyrim / classic-re)
    // =========================================================================
    inline constexpr std::uintptr_t g_thePlayer                = 0x01B2E8E4; // PlayerCharacter**
    inline constexpr std::uintptr_t g_TES                      = 0x01B2E864; // TES**
    inline constexpr std::uintptr_t g_main                     = 0x01B2E860; // Main**
    inline constexpr std::uintptr_t g_dataHandler              = 0x012E2CB8; // TESDataHandler**
    inline constexpr std::uintptr_t g_processLists             = 0x012E32E8; // ProcessLists** (Unknown012E32E8**)
    inline constexpr std::uintptr_t g_calendar                 = 0x012E35DC; // Calendar** (TimeGlobals**)
    inline constexpr std::uintptr_t g_sky                      = 0x01B1160C; // Sky* (inline global in TESV.exe)
    inline constexpr std::uintptr_t g_playerCamera             = 0x012E7288; // PlayerCamera**
    inline constexpr std::uintptr_t g_menuManager              = 0x012E3548; // MenuManager** / UI**
    inline constexpr std::uintptr_t g_uiManager                = 0x012E35E4; // UIManager** / UIMessageQueue**
    inline constexpr std::uintptr_t g_interfaceStrings         = 0x012E35E0; // UIStringHolder**
    inline constexpr std::uintptr_t g_defaultObjectManager     = 0x012E2500; // BGSDefaultObjectManager* (inline global)
    inline constexpr std::uintptr_t g_fixedStrings             = 0x012E2FC0; // FixedStrings*
    inline constexpr std::uintptr_t g_gameSettingCollection    = 0x012E7164; // GameSettingCollection**
    inline constexpr std::uintptr_t g_iniSettingCollection     = 0x01B97F14; // INISettingCollection**
    inline constexpr std::uintptr_t g_iniPrefSettingCollection = 0x01B8FAF8; // INIPrefSettingCollection**
    inline constexpr std::uintptr_t g_magicFavorites           = 0x01B2E39C; // MagicFavorites** (SKSE/libSkyrim)
    inline constexpr std::uintptr_t g_actorEquipManager        = 0x012E5FAC; // EquipManager** (SKSE/classic-re)
    inline constexpr std::uintptr_t g_faceGen                  = 0x012E3538; // FaceGen** (SKSE/po3-LE)
    inline constexpr std::uintptr_t g_actorValueList           = 0x012E2BDC; // ActorValueList** (SKSE GameData.cpp:80)
    inline constexpr std::uintptr_t g_taskPool                 = 0x01B38308; // BSTaskPool** (SKSE/classic-re)
    inline constexpr std::uintptr_t g_scriptEventSourceHolder  = 0x012E4C30; // ScriptEventSourceHolder* (inline global)
    inline constexpr std::uintptr_t g_invalidRefHandle         = 0x01310630; // uint32_t* (0)
    inline constexpr std::uintptr_t g_skyrimVM                 = 0x012E568C; // SkyrimVM** (SKSE/libSkyrim)
    inline constexpr std::uintptr_t g_consoleLog               = 0x01B10B58; // ConsoleLog**

    // =========================================================================
    // Story Event Sources (BSTEventSource<Event>*, inline globals in TESV.exe)
    // =========================================================================
    inline constexpr std::uintptr_t Evt_Harvested              = 0x012E5A74;
    inline constexpr std::uintptr_t Evt_BookRead               = 0x012E736C;
    inline constexpr std::uintptr_t Evt_ActorKill              = 0x01B38B48;
    inline constexpr std::uintptr_t Evt_Disarmed               = 0x01B38B7C;
    inline constexpr std::uintptr_t Evt_DragonSoulsGained      = 0x01B38F2C;
    inline constexpr std::uintptr_t Evt_CriticalHit            = 0x01B38FD0;
    inline constexpr std::uintptr_t Evt_SoulsTrapped           = 0x01B39028;
    inline constexpr std::uintptr_t Evt_SpellsLearned          = 0x01B3905C;
    inline constexpr std::uintptr_t Evt_SkillIncrease          = 0x01B397D0;
    inline constexpr std::uintptr_t Evt_LevelIncrease          = 0x01B39804;
    inline constexpr std::uintptr_t Evt_LocationDiscovery      = 0x01B39B58;
    inline constexpr std::uintptr_t Evt_ShoutAttack            = 0x01B39C90;
    inline constexpr std::uintptr_t Evt_PoisonedWeapon         = 0x01B39CC4;
    inline constexpr std::uintptr_t Evt_ItemCrafted            = 0x01B3E7F4;

    // EventDispatcher internal functions (SKSE GameEvents.h)
    inline constexpr std::uintptr_t Fn_EventDisp_AddSink       = 0x006E3E30;
    inline constexpr std::uintptr_t Fn_EventDisp_RemoveSink    = 0x008CE0C0;
    inline constexpr std::uintptr_t Fn_EventDisp_SendEvent     = 0x006EBC10;

    // =========================================================================
    // Papyrus VM (TESV.exe 1.9.32.0, verified SKSE 1.7.3 & libSkyrim)
    // =========================================================================
    inline constexpr std::uintptr_t BSScriptObject_HandlePolicy   = 0x01BA7008;
    inline constexpr std::uintptr_t BSScriptObject_GetHandle      = 0x00C307C0;
    inline constexpr std::uintptr_t BSScriptObject_IncRefCount    = 0x00C306A0;
    inline constexpr std::uintptr_t BSScriptObject_DecRefCount    = 0x00C30720;
    inline constexpr std::uintptr_t BSScriptObject_Dtor           = 0x00C30E90;
    inline constexpr std::uintptr_t BSScriptVariable_Assign       = 0x00C329E0;
    inline constexpr std::uintptr_t BSScriptVariable_Destroy      = 0x00C328E0;
    inline constexpr std::uintptr_t BSScriptArray_Ctor            = 0x00C3A050;
    inline constexpr std::uintptr_t BSScriptArray_Dtor            = 0x00C3A0A0;
    inline constexpr std::uintptr_t BSScriptStack_GetOffset       = 0x00C3A620;
    inline constexpr std::uintptr_t BSScriptStack_Get             = 0x00C3AC40;
    inline constexpr std::uintptr_t NativeFunctionBase_Ctor       = 0x00C46C00;
    inline constexpr std::uintptr_t NativeFunctionBase_Dtor       = 0x00C46AD0;
    inline constexpr std::uintptr_t NativeFunctionBase_GetParam   = 0x00C46F50;
    inline constexpr std::uintptr_t NativeFunctionBase_Invoke     = 0x00C46CB0;
    inline constexpr std::uintptr_t NativeFunctionBase_GetSource  = 0x00C46B10;
    inline constexpr std::uintptr_t NativeFunctionBase_GetParamName = 0x00C46F60;
    inline constexpr std::uintptr_t VMState_AllocateArray         = 0x00C49670;
    inline constexpr std::uintptr_t VMState_TraceStack            = 0x00C49A30;
    inline constexpr std::uintptr_t ObjectBindPolicy_BindObject   = 0x00C2BCD0;
    inline constexpr std::uintptr_t Fn_GetVMState                 = 0x0043C9C0; // __cdecl(BSTSmartPointer<VMState>&)

    // =========================================================================
    // Core Engine Functions (all verified against SKSE/libSkyrim/classic-re)
    // =========================================================================
    inline constexpr std::uintptr_t Fn_Runtime_DynamicCast        = 0x00F51DAE; // __cdecl(void*, uint32_t, const void*, const void*, uint32_t)
    inline constexpr std::uintptr_t Fn_LookupFormByID             = 0x00451A30; // __cdecl(FormID)
    inline constexpr std::uintptr_t Fn_LookupFormByEditorID       = 0x00451B60; // __cdecl(const char*)
    inline constexpr std::uintptr_t Fn_CreateRefHandleByREFR      = 0x0065CC00; // __cdecl(uint32_t&, TESObjectREFR*)
    inline constexpr std::uintptr_t Fn_LookupREFRByHandle         = 0x004A9180; // __cdecl(const uint32_t&, TESObjectREFR*&)

    inline constexpr std::uintptr_t Fn_TESForm_GetFile            = 0x004515B0; // __thiscall(const TESForm*, int32_t)
    inline constexpr std::uintptr_t Fn_TESForm_GetKeywordListFor  = 0x0044B2D0; // __cdecl(TESForm*)
    inline constexpr std::uintptr_t Fn_TESDescription_Get         = 0x0044FB70; // __thiscall(TESDescription*, BSString*, TESForm*, uint32_t)
    inline constexpr std::uintptr_t Fn_Condition_Match            = 0x005E9800; // __thiscall(const TESCondition*, TESObjectREFR*, TESObjectREFR*)
    inline constexpr std::uintptr_t Fn_Condition_Destroy          = 0x005E9440; // __thiscall(TESCondition*)
    inline constexpr std::uintptr_t Fn_BGSListForm_AddForm        = 0x004FB380; // __thiscall(BGSListForm*, TESForm*)
    inline constexpr std::uintptr_t Fn_BGSListForm_RemoveForm     = 0x004FB4A0; // __thiscall(BGSListForm*, TESForm*)
    inline constexpr std::uintptr_t Fn_BGSListForm_RevertList     = 0x004FB2F0; // __thiscall(BGSListForm*)

    inline constexpr std::uintptr_t Fn_TESObjectCELL_GetHavokWorld = 0x004C5430;
    inline constexpr std::uintptr_t Fn_TESObjectCELL_GetNorthRot  = 0x004C0FC0;
    inline constexpr std::uintptr_t Fn_TESObjectCELL_GetLandHeight = 0x004C2EE0; // __thiscall(TESObjectCELL*, NiPoint3&, float&)
    inline constexpr std::uintptr_t Fn_TESObjectCELL_LockEnter    = 0x004C0180;
    inline constexpr std::uintptr_t Fn_TESObjectCELL_LockExit     = 0x004C0190;
    inline constexpr std::uintptr_t Fn_TESObjectCELL_SetPublic    = 0x004C0260;

    inline constexpr std::uintptr_t Fn_TESObjectREFR_SetPos       = 0x004DCBA0; // __thiscall(TESObjectREFR*, NiPoint3*)
    inline constexpr std::uintptr_t Fn_TESObjectREFR_SetRot       = 0x004DC8F0; // __thiscall(TESObjectREFR*, NiPoint3*)
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetLockState = 0x004EB5B0; // __thiscall(const TESObjectREFR*)
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetLinkedRef = 0x004EA4B0; // __thiscall(TESObjectREFR*, BGSKeyword*)
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetScale     = 0x004D5230;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetWeight    = 0x004EA180;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetRefName   = 0x004DE820;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetWorldSpace = 0x004D5EB0;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetCurLoc    = 0x004D83C0;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetEncZone   = 0x004EA990;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_SetEncZone   = 0x004EA9E0;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetOwner     = 0x004EC0C0;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_SetOwner     = 0x004EC310;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_IsLimbSevered = 0x004D5B90;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_Activate     = 0x004E4230;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_SetDestroyed = 0x00450E30;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetLevel     = 0x004EAB60;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_HasEffectKwd = 0x004D57A0;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_GetHealthPct = 0x004EA050;
    inline constexpr std::uintptr_t Fn_TESObjectREFR_IsOffLimits  = 0x004DA760;

    inline constexpr std::uintptr_t Fn_BaseExtraList_Add          = 0x0040A790;
    inline constexpr std::uintptr_t Fn_BaseExtraList_RemoveByType = 0x0040BC10;
    inline constexpr std::uintptr_t Fn_BaseExtraList_RemovePtr    = 0x0040BB00;
    inline constexpr std::uintptr_t Fn_BaseExtraList_GetByType    = 0x0040A8A0;
    inline constexpr std::uintptr_t Fn_BaseExtraList_HasType      = 0x0040A760;
    inline constexpr std::uintptr_t Fn_BaseExtraList_GetCount     = 0x0040C190;
    inline constexpr std::uintptr_t Fn_BaseExtraList_GetSoulSize  = 0x0040C200;
    inline constexpr std::uintptr_t Fn_BaseExtraList_GetTextDisp  = 0x00418590;
    inline constexpr std::uintptr_t Fn_BaseExtraList_GetLinkedRef = 0x00415700;
    inline constexpr std::uintptr_t Fn_BaseExtraList_SetCharge    = 0x0040C780;
    inline constexpr std::uintptr_t Fn_BaseExtraList_SetSoul      = 0x0040C820;
    inline constexpr std::uintptr_t Fn_BaseExtraList_SetHealth    = 0x0040FC10;
    inline constexpr std::uintptr_t Fn_BaseExtraList_SetGhost     = 0x0040C940;
    inline constexpr std::uintptr_t Fn_BaseExtraList_SetRadius    = 0x00412A70;
    inline constexpr std::uintptr_t Fn_BaseExtraList_IsQuestItem  = 0x00418FE0;
    inline constexpr std::uintptr_t Fn_ExtraLock_GetLockLevel     = 0x00422390;

    inline constexpr std::uintptr_t Fn_Actor_AddSpell             = 0x006EC120;
    inline constexpr std::uintptr_t Fn_Actor_HasSpell             = 0x006EAF10;
    inline constexpr std::uintptr_t Fn_Actor_HasPerk              = 0x006AA190;
    inline constexpr std::uintptr_t Fn_Actor_Decapitate           = 0x006AA560;
    inline constexpr std::uintptr_t Fn_Actor_Kill                 = 0x006AC3A0;
    inline constexpr std::uintptr_t Fn_Actor_GetDetectionLevel    = 0x006AE830;
    inline constexpr std::uintptr_t Fn_Actor_IsSneaking           = 0x004D9290;
    inline constexpr std::uintptr_t Fn_Actor_IsRunning            = 0x006AB210;
    inline constexpr std::uintptr_t Fn_Actor_IsBlocking           = 0x006BBE60;
    inline constexpr std::uintptr_t Fn_Actor_IsGhost              = 0x006A8CA0;
    inline constexpr std::uintptr_t Fn_Actor_IsInMidAir           = 0x006A6EB0;
    inline constexpr std::uintptr_t Fn_Actor_IsOverencumbered     = 0x006AFED0;
    inline constexpr std::uintptr_t Fn_Actor_IsUndead             = 0x006AA0E0;
    inline constexpr std::uintptr_t Fn_Actor_IsHostileToActor     = 0x006D4360;
    inline constexpr std::uintptr_t Fn_Actor_GetLevel             = 0x006A7320;
    inline constexpr std::uintptr_t Fn_Actor_GetLightLevel        = 0x006AE980;
    inline constexpr std::uintptr_t Fn_Actor_GetMaxCarryWeight    = 0x006A8600;
    inline constexpr std::uintptr_t Fn_Actor_GetEquippedWeight    = 0x006BABD0;
    inline constexpr std::uintptr_t Fn_Actor_GetEquippedWeapon    = 0x006E0D20;
    inline constexpr std::uintptr_t Fn_Actor_GetEquippedShield    = 0x006E1BE0;
    inline constexpr std::uintptr_t Fn_Actor_GetCrimeFaction      = 0x006AED30;
    inline constexpr std::uintptr_t Fn_Actor_SetCrimeFaction      = 0x006CDA10;
    inline constexpr std::uintptr_t Fn_Actor_GetCurrentPackage    = 0x006A9AD0;
    inline constexpr std::uintptr_t Fn_Actor_GetSoulSize          = 0x006E8BC0;
    inline constexpr std::uintptr_t Fn_Actor_GetAVModifier        = 0x006DE980;
    inline constexpr std::uintptr_t Fn_Actor_VisitSpells          = 0x006EA380;
    inline constexpr std::uintptr_t Fn_Actor_ClearExtraArrows     = 0x006A9F20;
    inline constexpr std::uintptr_t Fn_Actor_ResetHealthAndLimbs  = 0x006B1CA0;
    inline constexpr std::uintptr_t Fn_Actor_EvaluatePackage      = 0x006BE790;
    inline constexpr std::uintptr_t Fn_Actor_QueueNiNodeUpdate    = 0x00730EE0;
    inline constexpr std::uintptr_t Fn_Actor_SetRace              = 0x006AF590;
    inline constexpr std::uintptr_t Fn_Actor_SetAlert             = 0x006A87A0;
    inline constexpr std::uintptr_t Fn_Actor_IsAlerted            = 0x006A87C0;
    inline constexpr std::uintptr_t Fn_Actor_EnableAI             = 0x006AA690;
    inline constexpr std::uintptr_t Fn_Actor_Dismount             = 0x006C2EA0;
    inline constexpr std::uintptr_t Fn_Actor_InterruptCast        = 0x006E8F60;
    inline constexpr std::uintptr_t Fn_Actor_TrapSoul             = 0x006EC950;
    inline constexpr std::uintptr_t Fn_Actor_SetFactionRank       = 0x006D0330;
    inline constexpr std::uintptr_t Fn_Actor_GetFactionReaction   = 0x006D0550;
    inline constexpr std::uintptr_t Fn_Actor_DoCombatSpellApply   = 0x006E4560;
    inline constexpr std::uintptr_t Fn_Actor_GetVoiceRecovery     = 0x006E8AE0;
    inline constexpr std::uintptr_t Fn_Actor_SetVoiceRecovery     = 0x006E8B10;
    inline constexpr std::uintptr_t Fn_Actor_GetWardState         = 0x006E87E0;
    inline constexpr std::uintptr_t Fn_Actor_UpdateArmorAbility   = 0x006E8650;
    inline constexpr std::uintptr_t Fn_Actor_UpdateWeaponAbility  = 0x006ED980;

    inline constexpr std::uintptr_t Fn_Player_OnCrosshairChanged  = 0x00739FD0;
    inline constexpr std::uintptr_t Fn_Player_SetPoison           = 0x007505E0;
    inline constexpr std::uintptr_t Fn_Player_GetArmorValue       = 0x007307E0;
    inline constexpr std::uintptr_t Fn_Player_GetDamage           = 0x00730810;
    inline constexpr std::uintptr_t Fn_Player_GetTintList         = 0x0055FF90;

    inline constexpr std::uintptr_t Fn_TESNPC_GetSex              = 0x0055B510;
    inline constexpr std::uintptr_t Fn_TESNPC_GetShortName        = 0x00560350;
    inline constexpr std::uintptr_t Fn_TESNPC_GetSkin             = 0x00560F70;
    inline constexpr std::uintptr_t Fn_TESNPC_SetDefaultOutfit    = 0x005610B0;
    inline constexpr std::uintptr_t Fn_TESNPC_SetSleepOutfit      = 0x005610D0;
    inline constexpr std::uintptr_t Fn_TESNPC_ChangeHeadPart      = 0x00567CE0;
    inline constexpr std::uintptr_t Fn_TESNPC_UpdateNeck          = 0x00567C30;

    inline constexpr std::uintptr_t Fn_EquipManager_EquipItem     = 0x006EF3E0;
    inline constexpr std::uintptr_t Fn_EquipManager_UnequipItem   = 0x006EE560;

    inline constexpr std::uintptr_t Fn_InventoryChanges_Get       = 0x00476800;
    inline constexpr std::uintptr_t Fn_InventoryChanges_GetOrCreate = 0x00477780;
    inline constexpr std::uintptr_t Fn_InventoryChanges_RemoveItem = 0x0047E920;
    inline constexpr std::uintptr_t Fn_InventoryChanges_GetTotalWt = 0x0047B5F0;
    inline constexpr std::uintptr_t Fn_InventoryEntry_IsWorn      = 0x004758C0;
    inline constexpr std::uintptr_t Fn_InventoryEntry_IsQuest     = 0x004759B0;
    inline constexpr std::uintptr_t Fn_InventoryEntry_GetValue    = 0x00475450;
    inline constexpr std::uintptr_t Fn_InventoryEntry_GenName     = 0x00475AA0;
    inline constexpr std::uintptr_t Fn_InventoryEntry_GetOwner    = 0x004755A0;
    inline constexpr std::uintptr_t Fn_InventoryEntry_GetSoulLvl  = 0x00475740;

    inline constexpr std::uintptr_t Fn_ActiveEffect_Dispel        = 0x00657160;
    inline constexpr std::uintptr_t Fn_TESQuest_GetAliasedRef     = 0x0056EE10; // CreateRefHandleByAliasID
    inline constexpr std::uintptr_t Fn_TESLeveledList_Calculate   = 0x00453640;
    inline constexpr std::uintptr_t Fn_Projectile_Launch          = 0x007A53F0;
    inline constexpr std::uintptr_t Fn_ProcessLists_StopEffShader = 0x00754840;
    inline constexpr std::uintptr_t Fn_ProcessLists_StopArtObj    = 0x00754900;
    inline constexpr std::uintptr_t Fn_ProcessLists_ResetDetect   = 0x00542970;
    inline constexpr std::uintptr_t Fn_ProcessLists_StopCombat    = 0x00758910;
    inline constexpr std::uintptr_t Fn_TaskPool_QueueRemoveSpell  = 0x006A3EA0;
    inline constexpr std::uintptr_t Fn_TaskPool_QueueDispelSpell  = 0x006A3ED0;

    // Verified TESV 1.9.32 Papyrus native callbacks (dump_functions_TESV_1_09_32.txt)
    inline constexpr std::uintptr_t Fn_Papyrus_ObjRef_RemoveItem  = 0x00909650;
    inline constexpr std::uintptr_t Fn_Papyrus_Debug_SetGodMode   = 0x008EE580;
    inline constexpr std::uintptr_t Fn_Papyrus_Actor_RemoveSpell  = 0x008E0DB0;
    inline constexpr std::uintptr_t Fn_Papyrus_Actor_SetAlpha     = 0x008DBB80;
    inline constexpr std::uintptr_t Fn_Papyrus_Actor_DispelAll    = 0x008DAEB0;
    inline constexpr std::uintptr_t Fn_Papyrus_Actor_DispelSpell  = 0x008E0E00;
    inline constexpr std::uintptr_t Fn_Papyrus_ShowNotification   = 0x008997A0;
    inline constexpr std::uintptr_t Fn_Papyrus_PlaySound3D        = 0x009172B0;
    inline constexpr std::uintptr_t Fn_Papyrus_StartQuest         = 0x00915E00;
    inline constexpr std::uintptr_t Fn_Papyrus_StopQuest          = 0x009158D0;
    inline constexpr std::uintptr_t Fn_Papyrus_MoveRefrToPos      = 0x0090C9F0;
    inline constexpr std::uintptr_t Fn_Reset3DState_Internal      = 0x00521740;
    inline constexpr std::uintptr_t Fn_PlayEffectShaderOn         = 0x004DDE90;

    inline constexpr std::uintptr_t Fn_INISetting_Get             = 0x005263E0;
    inline constexpr std::uintptr_t Fn_UIManager_AddMessage       = 0x00431B00;
    inline constexpr std::uintptr_t Fn_UIManager_CreateMsgData    = 0x00A5C300;
    inline constexpr std::uintptr_t Fn_MenuManager_IsMenuOpen     = 0x00A5CE90;
    inline constexpr std::uintptr_t Fn_SoundData_SetUp            = 0x00B9CB60;
    inline constexpr std::uintptr_t Fn_SoundData_Play             = 0x00B99ED0;
    inline constexpr std::uintptr_t Fn_SoundData_SetPos           = 0x00B9A0F0;
    inline constexpr std::uintptr_t Fn_SoundData_SetNiNode        = 0x00B9A2E0;

    // Graphics / Shaders / NetImmerse (verified SKSE 1.7.3 / libSkyrim / po3-LE)
    inline constexpr std::uintptr_t Fn_FaceGen_RegenerateHead     = 0x005A4B80;
    inline constexpr std::uintptr_t Fn_UpdateModelSkin            = 0x005A9810; // __cdecl(NiNode*, NiColorA**)
    inline constexpr std::uintptr_t Fn_UpdateModelHair            = 0x005A9890; // __cdecl(NiNode*, NiColorA**)
    inline constexpr std::uintptr_t Fn_CreateShaderMaterial       = 0x00C9A3E0;
    inline constexpr std::uintptr_t Fn_BSLightingMat_CopyFrom     = 0x00C97AC0;
    inline constexpr std::uintptr_t Fn_BSLightingProp_InitShader  = 0x00C89DD0;
    inline constexpr std::uintptr_t Fn_BSLightingProp_SetMat      = 0x00C6F920;
    inline constexpr std::uintptr_t Fn_BSLightingProp_SetFlags    = 0x00C6EEA0;
    inline constexpr std::uintptr_t Fn_BSLightingProp_HasFlags    = 0x0045C640;
    inline constexpr std::uintptr_t Fn_BSLightingProp_InvalTex    = 0x00C89810;
    inline constexpr std::uintptr_t Fn_BSLightingProp_InvalMat    = 0x00454EB0;
    inline constexpr std::uintptr_t Fn_BSShaderTextureSet_Ctor    = 0x00501EA0;
    inline constexpr std::uintptr_t Fn_NiAVObject_UpdateNode      = 0x00AAF320;
    inline constexpr std::uintptr_t Fn_NiAVObject_SetIsCulled     = 0x0042A5E0;
    inline constexpr std::uintptr_t Fn_NiObjectNET_AddExtraData   = 0x00AB44C0;
    inline constexpr std::uintptr_t Fn_NiNode_Ctor                = 0x00AAED00;
    inline constexpr std::uintptr_t Fn_BSFadeNode_Ctor            = 0x00C6BBE0;

    // Event Hooks (verified classic-re / libSkyrim)
    inline constexpr std::uintptr_t Fn_Sky_Update                 = 0x00595B80;
    inline constexpr std::uintptr_t Fn_SendHitEvent               = 0x006E3FF0;
    inline constexpr std::uintptr_t Fn_SendHitEvent_B             = 0x006E4060;
    inline constexpr std::uintptr_t Fn_SendBookReadEvent          = 0x00845CC0;

    // =========================================================================
    // VTables (TESV.exe 1.9.32.0)
    // =========================================================================
    inline constexpr std::uintptr_t Vtbl_Actor                     = 0x010CFCBC;
    inline constexpr std::uintptr_t Vtbl_Actor_MagicTarget         = 0x010CFC20;
    inline constexpr std::uintptr_t Vtbl_Actor_MoveFinishSink      = 0x010CFB84;
    inline constexpr std::uintptr_t Vtbl_Character                 = 0x010D16D4;
    inline constexpr std::uintptr_t Vtbl_Character_MagicTarget     = 0x010D1638;
    inline constexpr std::uintptr_t Vtbl_Character_MoveFinishSink  = 0x010D159C;
    inline constexpr std::uintptr_t Vtbl_PlayerCharacter           = 0x010D201C;
    inline constexpr std::uintptr_t Vtbl_Player_MagicTarget        = 0x010D1F80;
    inline constexpr std::uintptr_t Vtbl_Player_MoveFinishSink     = 0x010D1EE4;
    inline constexpr std::uintptr_t Vtbl_NonActorMagicTarget       = 0x01079800;
    inline constexpr std::uintptr_t Vtbl_ReanimateEffect           = 0x010C9BDC;
    inline constexpr std::uintptr_t Vtbl_FastTravelConfirmCallback = 0x010E9534;

    // =========================================================================
    // RTTI TypeDescriptors (100% verified from SKSE 1.7.3 GameRTTI.cpp)
    // =========================================================================
    inline constexpr std::uintptr_t RTTI_TESForm                   = 0x0123B000;
    inline constexpr std::uintptr_t RTTI_TESFullName               = 0x0123B0D8;
    inline constexpr std::uintptr_t RTTI_BGSKeywordForm            = 0x0123B0F4;
    inline constexpr std::uintptr_t RTTI_TESModelTextureSwap       = 0x0123B114;
    inline constexpr std::uintptr_t RTTI_TESModel                  = 0x0123B138;
    inline constexpr std::uintptr_t RTTI_TESIcon                   = 0x0123B150;
    inline constexpr std::uintptr_t RTTI_TESTexture                = 0x0123B168;
    inline constexpr std::uintptr_t RTTI_BGSMessageIcon            = 0x0123B184;
    inline constexpr std::uintptr_t RTTI_TESWeightForm             = 0x0123B1A4;
    inline constexpr std::uintptr_t RTTI_BGSEquipType              = 0x0123B1C0;
    inline constexpr std::uintptr_t RTTI_BGSDestructibleObjectForm = 0x0123B1DC;
    inline constexpr std::uintptr_t RTTI_BGSPickupPutdownSounds    = 0x0123B204;
    inline constexpr std::uintptr_t RTTI_TESEnchantableForm        = 0x0123BABC;
    inline constexpr std::uintptr_t RTTI_TESValueForm              = 0x0123BB58;
    inline constexpr std::uintptr_t RTTI_TESDescription            = 0x0123C0A4;
    inline constexpr std::uintptr_t RTTI_TESBipedModelForm         = 0x0123DEEC;
    inline constexpr std::uintptr_t RTTI_BGSBipedObjectForm        = 0x0123ED40;
    inline constexpr std::uintptr_t RTTI_BGSPerkRankArray          = 0x0123EF74;
    inline constexpr std::uintptr_t RTTI_TESProduceForm            = 0x0123F11C;
    inline constexpr std::uintptr_t RTTI_TESLeveledList            = 0x0123F13C;
    inline constexpr std::uintptr_t RTTI_TESContainer              = 0x0123F178;
    inline constexpr std::uintptr_t RTTI_TESAttackDamageForm       = 0x0123F194;

    inline constexpr std::uintptr_t RTTI_SpellItem                 = 0x0123B018;
    inline constexpr std::uintptr_t RTTI_AlchemyItem               = 0x0123B06C;
    inline constexpr std::uintptr_t RTTI_MagicItem                 = 0x0123B088;
    inline constexpr std::uintptr_t RTTI_BGSProjectile             = 0x0123B2D8;
    inline constexpr std::uintptr_t RTTI_BGSExplosion              = 0x0123B2F4;
    inline constexpr std::uintptr_t RTTI_TESEffectShader           = 0x0123B310;
    inline constexpr std::uintptr_t RTTI_BGSArtObject              = 0x0123B330;
    inline constexpr std::uintptr_t RTTI_BGSImpactDataSet          = 0x0123B34C;
    inline constexpr std::uintptr_t RTTI_EffectSetting             = 0x0123B6F0;
    inline constexpr std::uintptr_t RTTI_TESObjectLIGH             = 0x0123B918;
    inline constexpr std::uintptr_t RTTI_BGSReferenceEffect        = 0x0123B934;
    inline constexpr std::uintptr_t RTTI_BGSPerk                   = 0x0123B958;
    inline constexpr std::uintptr_t RTTI_TESImageSpaceModifier     = 0x0123B970;
    inline constexpr std::uintptr_t RTTI_EnchantmentItem           = 0x0123BA44;
    inline constexpr std::uintptr_t RTTI_BGSListForm               = 0x0123BA64;
    inline constexpr std::uintptr_t RTTI_IngredientItem            = 0x0123BB38;
    inline constexpr std::uintptr_t RTTI_ScrollItem                = 0x0123C088;
    inline constexpr std::uintptr_t RTTI_TESGlobal                 = 0x0123C1D4;
    inline constexpr std::uintptr_t RTTI_TESPackage                = 0x0123CFE0;
    inline constexpr std::uintptr_t RTTI_TESTopicInfo              = 0x0123CFFC;
    inline constexpr std::uintptr_t RTTI_TESFaction                = 0x0123D050;
    inline constexpr std::uintptr_t RTTI_BGSEncounterZone          = 0x0123D06C;
    inline constexpr std::uintptr_t RTTI_TESAmmo                   = 0x0123D08C;
    inline constexpr std::uintptr_t RTTI_TESKey                    = 0x0123D0A4;
    inline constexpr std::uintptr_t RTTI_TESObjectREFR             = 0x0123D0BC;
    inline constexpr std::uintptr_t RTTI_TESCombatStyle            = 0x0123D0D8;
    inline constexpr std::uintptr_t RTTI_TESActorBase              = 0x0123D0F8;
    inline constexpr std::uintptr_t RTTI_BGSScene                  = 0x0123D114;
    inline constexpr std::uintptr_t RTTI_TESQuest                  = 0x0123D12C;
    inline constexpr std::uintptr_t RTTI_BGSMessage                = 0x0123D198;
    inline constexpr std::uintptr_t RTTI_BGSKeyword                = 0x0123D1B4;
    inline constexpr std::uintptr_t RTTI_BGSMusicType              = 0x0123D7C0;
    inline constexpr std::uintptr_t RTTI_TESImageSpace             = 0x0123D83C;
    inline constexpr std::uintptr_t RTTI_TESObjectCELL             = 0x0123D880;
    inline constexpr std::uintptr_t RTTI_TESWorldSpace             = 0x0123D89C;
    inline constexpr std::uintptr_t RTTI_Actor                     = 0x0123EA2C;
    inline constexpr std::uintptr_t RTTI_TESNPC                    = 0x0123EA40;
    inline constexpr std::uintptr_t RTTI_TESObjectDOOR             = 0x0123EA58;
    inline constexpr std::uintptr_t RTTI_TESObjectMISC             = 0x0123EA74;
    inline constexpr std::uintptr_t RTTI_TESObjectSTAT             = 0x0123EA90;
    inline constexpr std::uintptr_t RTTI_BGSVoiceType              = 0x0123EAAC;
    inline constexpr std::uintptr_t RTTI_TESObjectACTI             = 0x0123EAC8;
    inline constexpr std::uintptr_t RTTI_TESObjectWEAP             = 0x0123EAFC;
    inline constexpr std::uintptr_t RTTI_BGSDebris                 = 0x0123EE54;
    inline constexpr std::uintptr_t RTTI_TESIdleForm               = 0x0123EF04;
    inline constexpr std::uintptr_t RTTI_TESObjectARMO             = 0x0123EFE8;
    inline constexpr std::uintptr_t RTTI_TESLevItem                = 0x0123F268;
    inline constexpr std::uintptr_t RTTI_BGSTextureSet             = 0x0123FB30;
    inline constexpr std::uintptr_t RTTI_TESRace                   = 0x0123FBA0;
    inline constexpr std::uintptr_t RTTI_TESLevSpell               = 0x0123FBB8;
    inline constexpr std::uintptr_t RTTI_TESShout                  = 0x0123FBD4;
    inline constexpr std::uintptr_t RTTI_BGSConstructibleObject    = 0x01241D14;
    inline constexpr std::uintptr_t RTTI_BGSHazard                 = 0x01241FC8;
    inline constexpr std::uintptr_t RTTI_BGSOutfit                 = 0x0124219C;
    inline constexpr std::uintptr_t RTTI_TESFlora                  = 0x0124275C;
    inline constexpr std::uintptr_t RTTI_TESFurniture              = 0x01242880;
    inline constexpr std::uintptr_t RTTI_TESLevCharacter           = 0x012429D4;
    inline constexpr std::uintptr_t RTTI_TESObjectANIO             = 0x01242DC0;
    inline constexpr std::uintptr_t RTTI_TESObjectARMA             = 0x01242EA4;
    inline constexpr std::uintptr_t RTTI_TESObjectBOOK             = 0x01242FB8;
    inline constexpr std::uintptr_t RTTI_TESObjectCONT             = 0x01243060;
    inline constexpr std::uintptr_t RTTI_TESObjectTREE             = 0x012433BC;
    inline constexpr std::uintptr_t RTTI_TESSoulGem                = 0x012435F8;
    inline constexpr std::uintptr_t RTTI_BGSLocation               = 0x012436A0;
    inline constexpr std::uintptr_t RTTI_BGSLightingTemplate       = 0x01243790;
    inline constexpr std::uintptr_t RTTI_TESClimate                = 0x01243DA8;
    inline constexpr std::uintptr_t RTTI_TESWeather                = 0x01243E48;
    inline constexpr std::uintptr_t RTTI_BGSCameraPath             = 0x0124589C;
    inline constexpr std::uintptr_t RTTI_BGSColorForm              = 0x01245BF0;
    inline constexpr std::uintptr_t RTTI_BGSFootstepSet            = 0x0124739C;
    inline constexpr std::uintptr_t RTTI_BGSMaterialObject         = 0x01247704;
    inline constexpr std::uintptr_t RTTI_BGSSoundDescriptorForm    = 0x0124813C;
    inline constexpr std::uintptr_t RTTI_TESLoadScreen             = 0x012488AC;
    inline constexpr std::uintptr_t RTTI_TESWordOfPower            = 0x01255C74;
    inline constexpr std::uintptr_t RTTI_BGSAssociationType        = 0x01255DBC;
    inline constexpr std::uintptr_t RTTI_BGSHeadPart               = 0x01256A98;
    inline constexpr std::uintptr_t RTTI_BGSBaseAlias              = 0x01256BEC;
    inline constexpr std::uintptr_t RTTI_BGSLocAlias               = 0x01256C08;
    inline constexpr std::uintptr_t RTTI_BGSRefAlias               = 0x01256F78;
    inline constexpr std::uintptr_t RTTI_TESClass                  = 0x012591C4;
    inline constexpr std::uintptr_t RTTI_Character                 = 0x01270EF4;
    inline constexpr std::uintptr_t RTTI_Projectile                = 0x01272C00;
    inline constexpr std::uintptr_t RTTI_PlayerCharacter           = 0x01277F1C;
    inline constexpr std::uintptr_t RTTI_ArrowProjectile           = 0x0128A654;
    inline constexpr std::uintptr_t RTTI_MissileProjectile         = 0x0128A674;
    inline constexpr std::uintptr_t RTTI_BarrierProjectile         = 0x0128A6E4;
    inline constexpr std::uintptr_t RTTI_BeamProjectile            = 0x0128A73C;
    inline constexpr std::uintptr_t RTTI_ConeProjectile            = 0x0128A798;
    inline constexpr std::uintptr_t RTTI_FlameProjectile           = 0x0128A834;
    inline constexpr std::uintptr_t RTTI_Hazard                    = 0x0128A874;

    // =========================================================================
    // NiRTTI pointers (100% verified from SKSE 1.7.3 NiRTTI.cpp)
    // =========================================================================
    inline constexpr std::uintptr_t NiRTTI_BSFaceGenNiNode          = 0x01B1DF44;
    inline constexpr std::uintptr_t NiRTTI_ModelReferenceEffect     = 0x01B2E20C;
    inline constexpr std::uintptr_t NiRTTI_ShaderReferenceEffect    = 0x01B2E254;
    inline constexpr std::uintptr_t NiRTTI_NiControllerManager      = 0x01B90490;
    inline constexpr std::uintptr_t NiRTTI_NiNode                   = 0x01B910F0;
    inline constexpr std::uintptr_t NiRTTI_NiAVObject               = 0x01B91100;
    inline constexpr std::uintptr_t NiRTTI_NiStringsExtraData       = 0x01B912E4;
    inline constexpr std::uintptr_t NiRTTI_NiTriShape               = 0x01B91430;
    inline constexpr std::uintptr_t NiRTTI_NiTriStrips              = 0x01B91440;
    inline constexpr std::uintptr_t NiRTTI_NiAlphaProperty          = 0x01B92454;
    inline constexpr std::uintptr_t NiRTTI_NiLight                  = 0x01B92474;
    inline constexpr std::uintptr_t NiRTTI_NiStringExtraData        = 0x01B924E0;
    inline constexpr std::uintptr_t NiRTTI_NiTimeController         = 0x01B92508;
    inline constexpr std::uintptr_t NiRTTI_NiPointLight             = 0x01B92548;
    inline constexpr std::uintptr_t NiRTTI_NiGeometry               = 0x01B9284C;
    inline constexpr std::uintptr_t NiRTTI_NiFloatsExtraData        = 0x01B92854;
    inline constexpr std::uintptr_t NiRTTI_NiIntegersExtraData      = 0x01B92AAC;
    inline constexpr std::uintptr_t NiRTTI_NiIntegerExtraData       = 0x01B92AB4;
    inline constexpr std::uintptr_t NiRTTI_NiFloatExtraData         = 0x01B92AC8;
    inline constexpr std::uintptr_t NiRTTI_NiBooleanExtraData       = 0x01B92AE0;
    inline constexpr std::uintptr_t NiRTTI_BSFadeNode               = 0x01BA72B8;
    inline constexpr std::uintptr_t NiRTTI_BSShaderProperty         = 0x01BA743C;
    inline constexpr std::uintptr_t NiRTTI_BSLightingShaderProperty = 0x01BA82E0;
    inline constexpr std::uintptr_t NiRTTI_BSEffectShaderProperty   = 0x01BA849C;
    inline constexpr std::uintptr_t NiRTTI_NiParticleSystem         = 0x01BB0AC4;
    inline constexpr std::uintptr_t NiRTTI_bhkCollisionObject       = 0x01BB0F04;
    inline constexpr std::uintptr_t NiRTTI_bhkRigidBody             = 0x01BB6BA4;
    inline constexpr std::uintptr_t NiRTTI_bhkCompressedMeshShape   = 0x01BBA3F8;
}
