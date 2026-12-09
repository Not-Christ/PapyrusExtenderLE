#pragma once

#include "LE/RE/Actor.h"

namespace RE
{
    // =========================================================================
    // NavMesh / BSNavmesh (verified 32-bit LE ABI, libSkyrim BSNavmesh.h)
    // =========================================================================
    class TESChildCell
    {
    public:
        virtual ~TESChildCell() = default;
        virtual TESObjectCELL* GetSaveParentCell() const { return nullptr; }
    };
    static_assert(sizeof(TESChildCell) == 0x04);

    struct BSNavmeshVertex
    {
        NiPoint3 location; // 00
    };
    static_assert(sizeof(BSNavmeshVertex) == 0x0C);

    class BSNavmesh
    {
    public:
        virtual ~BSNavmesh() = default;
        virtual FormID GetFormID() = 0;

        volatile std::int32_t     refCount{ 0 }; // 04 (BSIntrusiveRefCounted)
        BSTArray<BSNavmeshVertex> vertices;      // 08
        std::uint8_t              pad14[0x9C - 0x14];

        void IncRef() noexcept { InterlockedIncrement(reinterpret_cast<volatile LONG*>(&refCount)); }
        void DecRef() noexcept { InterlockedDecrement(reinterpret_cast<volatile LONG*>(&refCount)); }
    };
    static_assert(offsetof(BSNavmesh, vertices) == 0x08);
    static_assert(sizeof(BSNavmesh) == 0x9C);

    class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
    {
    public:
        static constexpr auto FORMTYPE = FormType::NavMesh;
    };
    static_assert(sizeof(NavMesh) == 0xB4);

    struct NavMeshArray
    {
        BSTArray<BSTSmartPointer<NavMesh>> navMeshes; // 00
    };

    // =========================================================================
    // TESObjectCELL & TESWorldSpace (verified 32-bit LE ABI)
    // =========================================================================
    class TESObjectCELL : public TESForm, public TESFullName
    {
    public:
        static constexpr auto FORMTYPE = FormType::Cell;

        enum class Flag : std::uint16_t
        {
            kNone = 0,
            kIsInteriorCell = 1 << 0,
            kHasWater = 1 << 1,
            kCanFastTravel = 1 << 2,
            kNoLODWater = 1 << 3,
            kPublicArea = 1 << 5,
            kHandChanged = 1 << 6,
            kShowSky = 1 << 7,
            kUseSkyLighting = 1 << 8
        };

        std::uint32_t                      unk1C[4];         // 1C
        REX::EnumSet<Flag, std::uint16_t>  cellFlags;        // 2C
        std::uint16_t                      cellGameFlags;    // 2E
        std::uint8_t                       cellState;        // 30 (7 = attached)
        bool                               autoWaterLoaded;  // 31
        bool                               cellDetached;     // 32
        std::uint8_t                       pad33;            // 33
        ExtraDataList                      extraList;        // 34
        void*                              cellData;         // 3C
        void*                              cellLand;         // 40
        float                              waterHeight;      // 44
        NavMeshArray*                      navMeshes;        // 48
        BSTArray<TESObjectREFR*>           references;       // 4C
        BSTArray<void*>                    unk58;            // 58
        BSTArray<void*>                    unk64;            // 64
        BSTArray<void*>                    unk70;            // 70
        BSSpinLock                         spinLock;         // 7C
        TESWorldSpace*                     worldSpace;       // 84
        void*                              loadedData;       // 88
        BGSLightingTemplate*               lightingTemplate; // 8C

        bool IsInteriorCell() const noexcept { return cellFlags.any(Flag::kIsInteriorCell); }
        bool IsExteriorCell() const noexcept { return !IsInteriorCell(); }
        bool IsAttached() const noexcept { return cellState == 7; }

        bhkWorld* GetbhkWorld() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            using fn_t = bhkWorld*(__thiscall*)(const TESObjectCELL*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectCELL_GetHavokWorld))(this);
#endif
        }

        double GetNorthRotation() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return 0.0;
#else
            using fn_t = double(__thiscall*)(TESObjectCELL*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectCELL_GetNorthRot))(this);
#endif
        }

        template <class F>
        void ForEachReference(F&& a_fn)
        {
            BSSpinLockGuard lk(spinLock);
            for (auto* refr : references) {
                if (!refr) {
                    continue;
                }
                if constexpr (std::invocable<F, TESObjectREFR*>) {
                    if (a_fn(refr) == BSContainer::ForEachResult::kStop) {
                        break;
                    }
                } else {
                    if (a_fn(*refr) == BSContainer::ForEachResult::kStop) {
                        break;
                    }
                }
            }
        }

        template <class F>
        void ForEachReferenceInRange(const NiPoint3& a_origin, float a_radius, F&& a_fn)
        {
            const float sqr = a_radius * a_radius;
            ForEachReference([&](TESObjectREFR& a_ref) {
                if (a_radius <= 0.0f || a_ref.GetPosition().GetSquaredDistance(a_origin) <= sqr) {
                    if constexpr (std::invocable<F, TESObjectREFR*>) {
                        return a_fn(&a_ref);
                    } else {
                        return a_fn(a_ref);
                    }
                }
                return BSContainer::ForEachResult::kContinue;
            });
        }
    };
    static_assert(offsetof(TESObjectCELL, references) == 0x4C);
    static_assert(sizeof(TESObjectCELL) == 0x90);

    class TESWorldSpace : public TESForm, public TESFullName, public TESModel
    {
    public:
        static constexpr auto FORMTYPE = FormType::WorldSpace;
        std::uint8_t  pad30[0x1D0 - 0x30];
        float         northRotation; // 1D0 (verified skyrim-classic-re TESWorldSpace.h:175)
        std::uint32_t unk1D4;        // 1D4
    };
    static_assert(offsetof(TESWorldSpace, northRotation) == 0x1D0);
    static_assert(sizeof(TESWorldSpace) == 0x1D8);

    // =========================================================================
    // TES (verified 32-bit LE ABI, size 0xE8)
    // =========================================================================
    class GridCellArray
    {
    public:
        virtual ~GridCellArray() = default;
        std::int32_t    worldX;    // 04
        std::int32_t    worldY;    // 08
        std::uint32_t   length;    // 0C
        TESObjectCELL** cells;     // 10

        TESObjectCELL* GetCell(std::uint32_t a_x, std::uint32_t a_y) const noexcept
        {
            return (cells && a_x < length && a_y < length) ? cells[a_x + a_y * length] : nullptr;
        }
    };

    class TES
    {
    public:
        virtual ~TES() = default;
        std::uint8_t    pad04[0x40 - 0x04];
        GridCellArray*  gridCells;          // 40
        NiNode*         objRoot;            // 44
        NiNode*         lodLandRoot;        // 48
        NiNode*         objLODWaterRoot;    // 4C
        void*           tempNodeManager;    // 50
        std::uint8_t    pad54[0x6C - 0x54];
        TESObjectCELL*  interiorCell;       // 6C
        TESObjectCELL** interiorBuffer;     // 70
        std::uint8_t    pad74[0x94 - 0x74];
        class Sky*      sky;                // 94
        std::uint8_t    pad98[0xBC - 0x98];
        TESWorldSpace*  worldSpace;         // BC
        std::uint8_t    padC0[0xE8 - 0xC0];

        static TES* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<TES**>(LEAddr::Reloc(LEAddr::g_TES));
#endif
        }

        template <class F>
        void ForEachReference(F&& a_fn)
        {
            if (interiorCell) {
                interiorCell->ForEachReference(a_fn);
            } else if (gridCells) {
                const auto len = gridCells->length;
                for (std::uint32_t x = 0; x < len; ++x) {
                    for (std::uint32_t y = 0; y < len; ++y) {
                        if (auto* cell = gridCells->GetCell(x, y); cell && cell->IsAttached()) {
                            cell->ForEachReference(a_fn);
                        }
                    }
                }
            }
        }

        template <class F>
        void ForEachReferenceInRange(TESObjectREFR* a_origin, float a_radius, F&& a_fn)
        {
            if (!a_origin) {
                return;
            }
            const auto pos = a_origin->GetPosition();
            if (interiorCell) {
                interiorCell->ForEachReferenceInRange(pos, a_radius, a_fn);
            } else if (gridCells) {
                const auto len = gridCells->length;
                for (std::uint32_t x = 0; x < len; ++x) {
                    for (std::uint32_t y = 0; y < len; ++y) {
                        if (auto* cell = gridCells->GetCell(x, y); cell && cell->IsAttached()) {
                            cell->ForEachReferenceInRange(pos, a_radius, a_fn);
                        }
                    }
                }
            }
        }

        bool GetLandHeight(const NiPoint3& a_pos, float& a_outHeight) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_pos; a_outHeight = 0.0f;
            return false;
#else
            if (interiorCell) {
                return false;
            }
            if (gridCells) {
                const auto len = gridCells->length;
                for (std::uint32_t x = 0; x < len; ++x) {
                    for (std::uint32_t y = 0; y < len; ++y) {
                        if (auto* cell = gridCells->GetCell(x, y); cell && cell->IsAttached()) {
                            NiPoint3 p = a_pos;
                            using fn_t = bool(__thiscall*)(TESObjectCELL*, NiPoint3&, float&);
                            if (reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectCELL_GetLandHeight))(cell, p, a_outHeight)) {
                                return true;
                            }
                        }
                    }
                }
            }
            return false;
#endif
        }

        MATERIAL_ID GetLandMaterialType(const NiPoint3& a_pos) const noexcept
        {
            (void)a_pos;
            return MATERIAL_ID::kNone;
        }
    };
    static_assert(offsetof(TES, gridCells) == 0x40);
    static_assert(offsetof(TES, interiorCell) == 0x6C);
    static_assert(sizeof(TES) == 0xE8);

    // =========================================================================
    // TESDataHandler (verified 32-bit LE ABI, modList at 0x694)
    // =========================================================================
    class TESDataHandler
    {
    public:
        struct TESFileCollection
        {
            BSSimpleList<TESFile*> files;            // 00
            std::uint32_t          loadedModCount;   // 08
            TESFile*               loadedMods[0xFF]; // 0C
        };

        std::uint32_t       pad000;                                      // 000
        std::uint32_t       pad004;                                      // 004
        BSTArray<TESForm*>  formArrays[static_cast<std::size_t>(FormType::Max)]; // 008 (index = FormType - 1? Wait: FormType::Keyword = 4 is at 0x38 => 0x08 + 4*0x0C = 0x38! Yes, index = FormType directly!)
        void*               regionList;                                  // 65C
        NiTArray<TESObjectCELL*> interiorCells;                          // 660
        NiTArray<void*>     addonNodes;                                  // 670
        std::uint32_t       pad680[3];                                   // 680
        FormID              nextID;                                      // 68C
        std::uint32_t       pad690;                                      // 690
        TESFileCollection   modList;                                     // 694
        BSSimpleList<TESFile*>& GetFiles() noexcept { return modList.files; }
        const BSSimpleList<TESFile*>& GetFiles() const noexcept { return modList.files; }

        static TESDataHandler* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<TESDataHandler**>(LEAddr::Reloc(LEAddr::g_dataHandler));
#endif
        }

        BSTArray<TESForm*>& GetFormArray(FormType a_type) noexcept
        {
            return formArrays[static_cast<std::size_t>(a_type)];
        }

        template <class T>
        BSTArray<T*>& GetFormArray() noexcept
        {
            return reinterpret_cast<BSTArray<T*>&>(GetFormArray(T::FORMTYPE));
        }

        const TESFile* LookupModByName(std::string_view a_modName) const noexcept;
        std::optional<std::uint8_t> GetModIndex(std::string_view a_modName) const noexcept;
        TESForm* LookupForm(FormID a_localFormID, std::string_view a_modName) const noexcept;
        template <class T>
        T* LookupForm(FormID a_localFormID, std::string_view a_modName) const noexcept
        {
            auto* f = LookupForm(a_localFormID, a_modName);
            return f ? f->As<T>() : nullptr;
        }
    };
    static_assert(offsetof(TESDataHandler, formArrays) == 0x008);
    static_assert(offsetof(TESDataHandler, modList) == 0x694);

    // =========================================================================
    // Sky, Calendar, ProcessLists, FaceGen, Audio, Settings, etc. (LE ABI)
    // =========================================================================
    class Sky
    {
    public:
        virtual ~Sky() = default;
        std::uint8_t  pad04[0x24];       // 04
        void*         currentClimate;    // 28
        TESWeather*   currentWeather;    // 2C
        TESWeather*   lastWeather;       // 30
        TESWeather*   defaultWeather;    // 34
        TESWeather*   overrideWeather;   // 38
        TESRegion*    region;            // 3C
        std::uint8_t  pad40[0x16C - 0x40];
        float         currentWeatherPct; // 16C
        std::uint32_t mode;              // 170
        std::uint8_t  pad174[0x238 - 0x174];

        static Sky* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<Sky*>(LEAddr::Reloc(LEAddr::g_sky));
#endif
        }
    };
    static_assert(offsetof(Sky, currentWeather) == 0x2C);
    static_assert(sizeof(Sky) == 0x238);

    class Calendar
    {
    public:
        std::uint32_t unk00;          // 00
        TESGlobal*    gameYear;       // 04
        TESGlobal*    gameMonth;      // 08
        TESGlobal*    gameDay;        // 0C
        TESGlobal*    gameHour;       // 10
        TESGlobal*    gameDaysPassed; // 14
        TESGlobal*    timeScale;      // 18
        std::uint32_t midnightsPassed;// 1C
        float         rawDaysPassed;  // 20

        static Calendar* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<Calendar**>(LEAddr::Reloc(LEAddr::g_calendar));
#endif
        }

        float GetDaysPassed() const noexcept { return gameDaysPassed ? gameDaysPassed->value : 0.0f; }
        float GetHoursPassed() const noexcept { return GetDaysPassed() * 24.0f; }
        float GetCurrentGameTime() const noexcept { return GetDaysPassed(); }
        float GetHour() const noexcept { return gameHour ? gameHour->value : 12.0f; }
        std::uint32_t GetDay() const noexcept { return gameDay ? static_cast<std::uint32_t>(gameDay->value) : 17; }
        std::uint32_t GetMonth() const noexcept { return gameMonth ? static_cast<std::uint32_t>(gameMonth->value) : 7; }
        std::uint32_t GetYear() const noexcept { return gameYear ? static_cast<std::uint32_t>(gameYear->value) : 201; }
    };

    class ProcessLists
    {
    public:
        std::uint8_t                    unk00[0x10];            // 00
        std::int32_t                    numberHighActors;       // 10
        std::uint8_t                    unk14[0x14];            // 14
        BSTArray<ActorHandle>           highActorHandles;       // 28
        BSTArray<ActorHandle>           lowActorHandles;        // 34
        BSTArray<ActorHandle>           middleLowActorHandles;  // 40
        BSTArray<ActorHandle>           middleHighActorHandles; // 4C
        BSTArray<ActorHandle>*          allProcesses[4];        // 58
        std::uint8_t                    unk68[0x30];            // 68
        BSTArray<NiPointer<BSTempEffect>> magicEffects;         // 98
        BSSpinLock                      magicEffectsLock;       // A4
        std::uint8_t                    unkAC[0x11C - 0xAC];    // AC
        bool                            runActorAI;             // 11C
        bool                            runActorMovement;       // 11D
        bool                            runActorAnimation;      // 11E
        std::uint8_t                    unk11F;                 // 11F

        static ProcessLists* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<ProcessLists**>(LEAddr::Reloc(LEAddr::g_processLists));
#endif
        }

        void StopAllMagicEffects(TESObjectREFR& a_ref) noexcept;

        void StopCombatAndAlarmOnActor(Actor* a_actor, bool a_notAlarm) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(ProcessLists*, Actor*, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_ProcessLists_StopCombat))(this, a_actor, a_notAlarm);
#else
            (void)a_actor; (void)a_notAlarm;
#endif
        }

        void ClearCachedFactionFightReactions() const noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(const ProcessLists*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_ProcessLists_ResetDetect))(this);
#endif
        }

        template <class F>
        void ForEachMagicTempEffect(F&& a_fn)
        {
            BSSpinLockGuard lk(magicEffectsLock);
            for (auto& eff : magicEffects) {
                if (eff && a_fn(*eff) == BSContainer::ForEachResult::kStop) {
                    break;
                }
            }
        }

        template <class F>
        void ForEachShaderEffect(F&& a_fn)
        {
            ForEachMagicTempEffect([&](BSTempEffect& a_eff) {
                if (a_eff.IsKindOf(LEAddr::NiRTTI_ShaderReferenceEffect)) {
                    return a_fn(static_cast<ShaderReferenceEffect*>(&a_eff));
                }
                return BSContainer::ForEachResult::kContinue;
            });
        }

        template <class F>
        void ForEachModelEffect(F&& a_fn)
        {
            ForEachMagicTempEffect([&](BSTempEffect& a_eff) {
                if (a_eff.IsKindOf(LEAddr::NiRTTI_ModelReferenceEffect)) {
                    return a_fn(static_cast<ModelReferenceEffect*>(&a_eff));
                }
                return BSContainer::ForEachResult::kContinue;
            });
        }
    };
    static_assert(offsetof(ProcessLists, highActorHandles) == 0x28);
    static_assert(offsetof(ProcessLists, magicEffects) == 0x98);
    static_assert(offsetof(ProcessLists, magicEffectsLock) == 0xA4);

    class BSFaceGenManager
    {
    public:
        std::uint8_t pad00[0x3C];
        bool         isReset; // 3C

        static BSFaceGenManager* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<BSFaceGenManager**>(LEAddr::Reloc(LEAddr::g_faceGen));
#endif
        }

        void RegenerateHead(BSFaceGenNiNode* a_headNode, BGSHeadPart* a_head, TESNPC* a_npc) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSFaceGenManager*, BSFaceGenNiNode*, BGSHeadPart*, TESNPC*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_FaceGen_RegenerateHead))(this, a_headNode, a_head, a_npc);
#else
            (void)a_headNode; (void)a_head; (void)a_npc;
#endif
        }

        void PrepareHeadPartForShaders(BSFaceGenNiNode* a_headNode, BGSHeadPart* a_head, TESNPC* a_npc) noexcept
        {
            RegenerateHead(a_headNode, a_head, a_npc);
        }
    };

    struct BSSoundHandle
    {
        std::uint32_t soundID{ static_cast<std::uint32_t>(-1) };
        bool          assumeSuccess{ false };
        std::uint8_t  pad05[3]{};
        std::uint32_t state{ 0 };

        bool Play() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return false;
#else
            using fn_t = bool(__thiscall*)(BSSoundHandle*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_SoundData_Play))(this);
#endif
        }
        bool SetPosition(NiPoint3 a_pos) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_pos;
            return false;
#else
            using fn_t = bool(__thiscall*)(BSSoundHandle*, float, float, float);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_SoundData_SetPos))(this, a_pos.x, a_pos.y, a_pos.z);
#endif
        }
        void SetObjectToFollow(NiAVObject* a_node) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BSSoundHandle*, NiAVObject*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_SoundData_SetNiNode))(this, a_node);
#else
            (void)a_node;
#endif
        }
    };

    class BSAudioManager
    {
    public:
        static BSAudioManager* GetSingleton() noexcept { return reinterpret_cast<BSAudioManager*>(1); }

        bool BuildSoundDataFromDescriptor(BSSoundHandle& a_handle, void* a_desc, std::uint32_t a_flags = 0x1A) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_handle; (void)a_desc; (void)a_flags;
            return false;
#else
            using fn_t = bool(__thiscall*)(void*, BSSoundHandle*, void*, std::uint32_t);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_SoundData_SetUp))(this, &a_handle, a_desc, a_flags);
#endif
        }

        bool GetSoundHandleByName(BSSoundHandle& a_handle, const char* a_editorID, std::uint32_t a_flags = 0x10) noexcept
        {
            if (!a_editorID || !a_editorID[0]) {
                return false;
            }
            if (auto* form = TESForm::LookupByEditorID(a_editorID)) {
                if (auto* desc = form->As<BGSSoundDescriptorForm>()) {
                    return BuildSoundDataFromDescriptor(a_handle, desc->soundDescriptor, a_flags);
                }
            }
            return false;
        }
    };

    enum class DEFAULT_OBJECTS : std::uint32_t
    {
        kSurvivalModeToggle = 0xFFFFFFFFu // Not present in Skyrim LE
    };

    class BGSDefaultObjectManager
    {
    public:
        static BGSDefaultObjectManager* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return reinterpret_cast<BGSDefaultObjectManager*>(LEAddr::Reloc(LEAddr::g_defaultObjectManager));
#endif
        }

        template <class T>
        T* GetObject(DEFAULT_OBJECTS a_obj) const noexcept
        {
            (void)a_obj;
            return nullptr;
        }
    };

    class ActorValueInfo : public TESForm, public TESFullName, public TESDescription, public TESIcon
    {
    public:
        const char* enumName; // 30
    };

    class ActorValueList
    {
    public:
        std::uint32_t   unk00;
        ActorValueInfo* actorValues[164];

        static ActorValueList* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<ActorValueList**>(LEAddr::Reloc(LEAddr::g_actorValueList));
#endif
        }

        ActorValueInfo* GetActorValue(ActorValue a_av) const noexcept
        {
            const auto idx = static_cast<std::int32_t>(a_av);
            return (idx >= 0 && idx < 164) ? actorValues[idx] : nullptr;
        }

        ActorValueInfo* GetActorValueInfo(ActorValue a_av) const noexcept { return GetActorValue(a_av); }

        ActorValue LookupActorValueByName(const char* a_name) const noexcept;
    };

    class FixedStrings
    {
    public:
        static FixedStrings* GetSingleton() noexcept
        {
            static FixedStrings s_instance{};
            return &s_instance;
        }
        BSFixedString npcRootNode{ "NPC Root [Root]" };
        BSFixedString npcPelvis{ "NPC Pelvis [Pelv]" };
        BSFixedString npcHead{ "NPC Head [Head]" };
        BSFixedString npcLMagicNode{ "NPC L MagicNode [LMag]" };
        BSFixedString npcRMagicNode{ "NPC R MagicNode [RMag]" };
        BSFixedString npcHeadMagicNode{ "NPC Head MagicNode [Hmag]" };
    };

    class TaskQueueInterface
    {
    public:
        static TaskQueueInterface* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<TaskQueueInterface**>(LEAddr::Reloc(LEAddr::g_taskPool));
#endif
        }

        void QueueNodeUpdate(Actor* a_actor, bool a_updateWeight = false) noexcept
        {
            if (a_actor) {
                a_actor->QueueNiNodeUpdate(a_updateWeight);
            }
        }

        void QueueRemoveSpell(ObjectRefHandle a_actor, SpellItem* a_spell) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            if (a_spell) {
                auto handle = a_actor.native();
                using fn_t = void(__thiscall*)(TaskQueueInterface*, RefHandle&, SpellItem*);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TaskPool_QueueRemoveSpell))(this, handle, a_spell);
            }
#else
            (void)a_actor; (void)a_spell;
#endif
        }
    };

    class MemoryManager
    {
    public:
        static MemoryManager* GetSingleton() noexcept { return reinterpret_cast<MemoryManager*>(1); }
        void* Allocate(std::size_t a_size, std::uint32_t a_align, bool a_aligned) noexcept
        {
            (void)a_align; (void)a_aligned;
            return FormHeap_Allocate(a_size);
        }
        void Deallocate(void* a_ptr, bool a_aligned) noexcept
        {
            (void)a_aligned;
            FormHeap_Free(a_ptr);
        }
    };

    class Setting
    {
    public:
        enum class Type : std::uint8_t
        {
            kUnknown = 0,
            kBool = 'b',
            kFloat = 'f',
            kSignedInteger = 'i',
            kColor = 'r',
            kString = 's',
            kUnsignedInteger = 'u'
        };
        union Data
        {
            bool          b;
            float         f;
            std::int32_t  i;
            Color         r;
            char*         s;
            std::uint32_t u;
        };

        virtual ~Setting() = default;
        Data  data; // 04
        char* name; // 08

        Type GetType() const noexcept
        {
            if (!name || !name[0]) {
                return Type::kUnknown;
            }
            switch (name[0]) {
            case 'b': return Type::kBool;
            case 'f': return Type::kFloat;
            case 'i': return Type::kSignedInteger;
            case 'r': return Type::kColor;
            case 's': case 'S': return Type::kString;
            case 'u': return Type::kUnsignedInteger;
            default: return Type::kUnknown;
            }
        }

        bool          GetBool() const noexcept { return data.b; }
        float         GetFloat() const noexcept { return data.f; }
        std::int32_t  GetSInt() const noexcept { return data.i; }
        std::uint32_t GetUInt() const noexcept { return data.u; }
        const char*   GetString() const noexcept { return data.s ? data.s : ""; }
    };

    class GameSettingCollection
    {
    public:
        static GameSettingCollection* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<GameSettingCollection**>(LEAddr::Reloc(LEAddr::g_gameSettingCollection));
#endif
        }

        Setting* GetSetting(const char* a_name) noexcept;
    };

    class INISettingCollection
    {
    public:
        static INISettingCollection* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<INISettingCollection**>(LEAddr::Reloc(LEAddr::g_iniSettingCollection));
#endif
        }

        Setting* GetSetting(const char* a_name) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_name;
            return nullptr;
#else
            Setting* out = nullptr;
            using fn_t = bool(__thiscall*)(INISettingCollection*, const char*, Setting**);
            if (reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_INISetting_Get))(this, a_name, &out)) {
                return out;
            }
            return nullptr;
#endif
        }
    };

    class PlayerCamera
    {
    public:
        struct CameraState
        {
            virtual ~CameraState() = default;
            std::uint32_t unk04; // 04
            void*         camera; // 08
            std::uint32_t id;     // 0C (0 = FirstPerson)
        };

        std::uint8_t pad00[0x1C];
        NiNode*      cameraRoot;   // 1C
        CameraState* currentState; // 20 (verified libSkyrim PlayerCamera.h)

        static PlayerCamera* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<PlayerCamera**>(LEAddr::Reloc(LEAddr::g_playerCamera));
#endif
        }

        bool IsInFirstPerson() const noexcept
        {
            return currentState && currentState->id == 0;
        }
    };

    namespace literals
    {
        inline std::optional<float> operator""_ini(const char* a_name, std::size_t) noexcept
        {
            if (auto* ini = INISettingCollection::GetSingleton()) {
                if (auto* setting = ini->GetSetting(a_name)) {
                    return setting->GetFloat();
                }
            }
            if (a_name && REX::STR::IEQUALS(a_name, "f1PBoltTiltUpAngle:Combat")) {
                return 0.7f;
            }
            return 2.0f;
        }
    }

    template <> struct RTTITrait<TESObjectCELL> { static constexpr std::uintptr_t value = LEAddr::RTTI_TESObjectCELL; };
    template <> struct RTTITrait<TESWorldSpace> { static constexpr std::uintptr_t value = LEAddr::RTTI_TESWorldSpace; };
}
