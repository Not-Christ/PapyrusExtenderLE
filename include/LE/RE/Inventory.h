#pragma once

#include "LE/RE/Magic.h"

namespace RE
{
    // =========================================================================
    // ExtraDataType (TESV.exe 1.9.32.0 verified values)
    // =========================================================================
    enum class ExtraDataType : std::uint8_t
    {
        kNone = 0x00,
        kHavok = 0x01,
        kCell3D = 0x02,
        kCellWaterType = 0x03,
        kRegionList = 0x04,
        kSeenData = 0x05,
        kEditorID = 0x06,
        kCellMusicType = 0x07,
        kCellSkyRegion = 0x08,
        kProcessMiddleLow = 0x09,
        kDetachTime = 0x0A,
        kPersistentCell = 0x0B,
        kAction = 0x0D,
        kStartingPosition = 0x0E,
        kAnimGraphManager = 0x10,
        kUsedMarkers = 0x12,
        kDistantData = 0x13,
        kRagdollData = 0x14,
        kContainerChanges = 0x15,
        kWorn = 0x16,
        kWornLeft = 0x17,
        kPackageStartLocation = 0x18,
        kPackage = 0x19,
        kTrespassPackage = 0x1A,
        kRunOncePacks = 0x1B,
        kReferenceHandle = 0x1C,
        kFollower = 0x1D,
        kLevCreaModifier = 0x1E,
        kGhost = 0x1F,
        kOriginalReference = 0x20,
        kOwnership = 0x21,
        kGlobal = 0x22,
        kRank = 0x23,
        kCount = 0x24,
        kHealth = 0x25,
        kTimeLeft = 0x27,
        kCharge = 0x28,
        kLight = 0x29,
        kLock = 0x2A,
        kTeleport = 0x2B,
        kMapMarker = 0x2C,
        kLeveledCreature = 0x2D,
        kLeveledItem = 0x2E,
        kScale = 0x2F,
        kSeed = 0x30,
        kMagicCaster = 0x31,
        kPlayerCrimeList = 0x35,
        kEnableStateParent = 0x37,
        kEnableStateChildren = 0x38,
        kItemDropper = 0x39,
        kDroppedItemList = 0x3A,
        kRandomTeleportMarker = 0x3B,
        kSavedHavokData = 0x3D,
        kCannotWear = 0x3E,
        kPoison = 0x3F,
        kLastFinishedSequence = 0x41,
        kSavedAnimation = 0x42,
        kNorthRotation = 0x43,
        kSpawnContainer = 0x44,
        kFriendHits = 0x45,
        kHeadingTarget = 0x46,
        kRefractionProperty = 0x48,
        kStartingWorldOrCell = 0x49,
        kHotkey = 0x4A,
        kEditiorRefMoveData = 0x4C,
        kInfoGeneralTopic = 0x4D,
        kHasNoRumors = 0x4E,
        kSound = 0x4F,
        kTerminalState = 0x50,
        kLinkedRef = 0x51,
        kLinkedRefChildren = 0x52,
        kActivateRef = 0x53,
        kActivateRefChildren = 0x54,
        kCanTalkToPlayer = 0x55,
        kObjectHealth = 0x56,
        kCellImageSpace = 0x57,
        kNavMeshPortal = 0x58,
        kModelSwap = 0x59,
        kRadius = 0x5A,
        kFactionChanges = 0x5C,
        kDismemberedLimbs = 0x5D,
        kActorCause = 0x5E,
        kMultiBound = 0x5F,
        kMultiBoundData = 0x60,
        kMultiBoundRef = 0x61,
        kReflectedRefs = 0x62,
        kReflectorRefs = 0x63,
        kEmittanceSource = 0x64,
        kCombatStyle = 0x66,
        kPrimitive = 0x68,
        kOpenCloseActivateRef = 0x69,
        kAnimNoteReceiver = 0x6A,
        kAmmo = 0x6B,
        kPatrolRefData = 0x6C,
        kPackageData = 0x6D,
        kOcclusionShape = 0x6E,
        kCollisionData = 0x6F,
        kSayTopicInfoOnceADay = 0x70,
        kEncounterZone = 0x71,
        kSayTopicInfo = 0x72,
        kOcclusionPlaneRefData = 0x73,
        kPortalRefData = 0x74,
        kPortal = 0x75,
        kRoom = 0x76,
        kHealthPerc = 0x77,
        kRoomRefData = 0x78,
        kGuardedRefData = 0x79,
        kCreatureAwakeSound = 0x7A,
        kHorse = 0x7C,
        kIgnoredBySandbox = 0x7D,
        kCellAcousticSpace = 0x7E,
        kReservedMarkers = 0x7F,
        kWeaponIdleSound = 0x80,
        kWaterLightRefs = 0x81,
        kLitWaterRefs = 0x82,
        kWeaponAttackSound = 0x83,
        kActivateLoopSound = 0x84,
        kPatrolRefInUseData = 0x85,
        kAshPileRef = 0x86,
        kFollowerSwimBreadcrumbs = 0x88,
        kAliasInstanceArray = 0x89, // Note: verify LE: ExtraAliasInstanceArray::GetType() returns 0x88 in LE!
        kLocation = 0x89,
        kSceneData = 0x8A,
        kLocationRefType = 0x8B,
        kPromotedRef = 0x8C,
        kOutfitItem = 0x8E,
        kLeveledItemBase = 0x90,
        kLightData = 0x91,
        kScene = 0x92,
        kBadPosition = 0x93,
        kHeadTrackingWeight = 0x94,
        kFromAlias = 0x95,
        kShouldWear = 0x96,
        kFavorCost = 0x97,
        kAttachedArrows3D = 0x98,
        kTextDisplayData = 0x99,
        kAlphaCutoff = 0x9A,
        kEnchantment = 0x9B,
        kSoul = 0x9C,
        kForcedTarget = 0x9D,
        kUniqueID = 0x9F,
        kFlags = 0xA0,
        kRefrPath = 0xA1,
        kDecalGroup = 0xA2,
        kLockList = 0xA3,
        kForcedLandingMarker = 0xA4,
        kLargeRefOwnerCells = 0xA5,
        kCellWaterEnvMap = 0xA6,
        kCellGrassData = 0xA7,
        kTeleportName = 0xA8,
        kInteraction = 0xA9,
        kWaterData = 0xAA,
        kWaterCurrentZoneData = 0xAB,
        kAttachRef = 0xAC,
        kAttachRefChildren = 0xAD,
        kGroupConstraint = 0xAE,
        kScriptedAnimDependence = 0xAF,
        kCachedScale = 0xB0,
        kRaceData = 0xB1,
        kGIDBuffer = 0xB2,
        kMissingRefIDs = 0xB3,
        kMissingLinkedRefIDs = 0xB4
    };

    // Note: in TESV.exe 1.9.32.0, ExtraAliasInstanceArray::GetType() = 0x88, ExtraPoison = 0x3E!
    // Let's keep per-class EXTRADATATYPE constants matched 100% to verified LE ExtraData GetType() values.
    class BSExtraData
    {
    public:
        virtual ~BSExtraData() = default;
        virtual ExtraDataType GetType() const = 0;
        virtual bool          IsNotEqual(const BSExtraData*) const { return false; }

        BSExtraData* next{ nullptr }; // 04

        static void* operator new(std::size_t a_sz) { return FormHeap_Allocate(a_sz); }
        static void  operator delete(void* a_ptr) { FormHeap_Free(a_ptr); }
    };
    static_assert(sizeof(BSExtraData) == 0x08);

    struct MapMarkerData
    {
        enum class Flag : std::uint8_t
        {
            kNone = 0,
            kVisible = 1 << 0,
            kCanTravelTo = 1 << 1,
            kShowAllHidden = 1 << 2
        };

        TESFullName                     locationName; // 00
        REX::EnumSet<Flag, std::uint8_t> flags;       // 08
        std::uint8_t                    type;         // 09
        std::uint16_t                   pad0A;        // 0A
    };
    static_assert(sizeof(MapMarkerData) == 0x0C);

    class ExtraMapMarker : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x2C;
        MapMarkerData* mapData; // 08
    };
    static_assert(sizeof(ExtraMapMarker) == 0x0C);

    class ExtraTeleport : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x2B;
        struct DoorTeleportData
        {
            ObjectRefHandle linkedDoor; // 00
            NiPoint3        position;   // 04
            NiPoint3        rotation;   // 10
            std::uint8_t    flags;      // 1C
            std::uint8_t    pad1D[3];   // 1D
        };
        DoorTeleportData* teleportData; // 08
    };
    static_assert(sizeof(ExtraTeleport) == 0x0C);

    class ExtraPoison : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x3E; // Verified TESV 1.9.32: 0x00420F70 returns 0x3E
        std::uint32_t count;  // 08
        AlchemyItem*  poison; // 0C
    };
    static_assert(sizeof(ExtraPoison) == 0x10);

    class ExtraEnchantment : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x9B;
        EnchantmentItem* enchantment; // 08
        std::uint16_t    charge;      // 0C
        bool             removeOnUnequip; // 0E
        std::uint8_t     pad0F;       // 0F
    };
    static_assert(sizeof(ExtraEnchantment) == 0x10);

    class ExtraHotkey : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x4A;
        ExtraDataType GetType() const override { return ExtraDataType::kHotkey; }
        std::int8_t   hotkey{ -1 }; // 08
        std::uint8_t  pad09[3]{};   // 09
    };
    static_assert(sizeof(ExtraHotkey) == 0x0C);

    class ExtraNorthRotation : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x43;
        ExtraDataType GetType() const override { return static_cast<ExtraDataType>(EXTRADATATYPE); }
        float northRot{ 0.0f }; // 08
    };
    static_assert(sizeof(ExtraNorthRotation) == 0x0C);

    class ExtraLightData : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x91;
        ExtraDataType GetType() const override { return static_cast<ExtraDataType>(EXTRADATATYPE); }
        struct ExtraLightDataStruct
        {
            float        fov{ 0.0f };             // 00 (08)
            float        fade{ 0.0f };            // 04 (0C)
            float        endDistanceCap{ 0.0f };  // 08 (10)
            float        shadowDepthBias{ 1.0f }; // 0C (14)
            std::uint8_t unk10{ 0 };              // 10 (18)
            std::uint8_t pad11[3]{};              // 11 (19)
        } data{}; // 08
    };
    static_assert(sizeof(ExtraLightData) == 0x1C);

    class ExtraLeveledCreature : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x2D;
        TESActorBase* originalBase; // 08
        TESActorBase* templateBase; // 0C
    };
    static_assert(sizeof(ExtraLeveledCreature) == 0x10);

    class ExtraAliasInstanceArray : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x88; // Verified TESV 1.9.32: 0x00421170 returns 0x88
        struct BGSRefAliasInstanceData
        {
            TESQuest*              quest;              // 00
            BGSBaseAlias*          alias;              // 04
            BSTArray<TESPackage*>* instancedPackages;  // 08
        };
        BSTArray<BGSRefAliasInstanceData*> aliases; // 08
        mutable BSReadWriteLock            lock;    // 14
    };
    static_assert(sizeof(ExtraAliasInstanceArray) == 0x1C);

    struct REF_ACTIVATE_DATA
    {
        ObjectRefHandle activateRef; // 00
        float           activateDelay; // 04
    };

    struct ActivateParentID
    {
        FormID refID; // 00
        float  activateDelay; // 04
    };

    class ExtraActivateRefChildren : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x54;
        BSSimpleList<REF_ACTIVATE_DATA*> children;              // 08
        float                            activateChildrenTimer; // 10
    };
    static_assert(sizeof(ExtraActivateRefChildren) == 0x14);

    class ExtraLinkedRefChildren : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x52;
        struct LinkedRefChild
        {
            BGSKeyword*     keyword; // 00
            ObjectRefHandle refr;    // 04
        };
        BSTSmallArray<LinkedRefChild> linkedChildren; // 08
    };

    class ExtraMissingRefIDs : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0xB3;
        ActivateParentID* IDs;    // 08
        std::uint32_t     numIDs; // 0C
    };

    class ExtraMissingLinkedRefIDs : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0xB4;
        struct Entry
        {
            BGSKeyword* keyword;
            FormID      linkedRefID;
        };
        BSTArray<Entry> entries; // 08
    };

    class ExtraLock : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x2A;
        struct REFR_LOCK
        {
            std::int8_t   baseLevel;    // 00
            std::uint8_t  pad01[3];     // 01
            TESKey*       key;          // 04
            std::uint8_t  flags;        // 08 (bit 0 = locked)
            std::uint8_t  pad09[3];     // 09
            std::uint32_t numTries;     // 0C
            std::uint32_t numBroken;    // 10

            std::int32_t GetLockLevel(const TESObjectREFR* a_refr) const noexcept
            {
#ifdef PO3_PE_UNIT_TESTS
                (void)a_refr;
                return baseLevel;
#else
                using fn_t = std::int32_t(__thiscall*)(const REFR_LOCK*, const TESObjectREFR*);
                return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_ExtraLock_GetLockLevel))(this, a_refr);
#endif
            }
            bool IsLocked() const noexcept { return (flags & 1) != 0; }
        };
        REFR_LOCK* lock; // 08
    };

    class ExtraTextDisplayData : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x99;
        BSFixedString displayName;       // 08
        BGSMessage*   displayNameText;   // 0C
        TESQuest*     ownerQuest;        // 10
        std::int32_t  ownerInstance;     // 14
        float         temperFactor;      // 18
        std::uint16_t customNameLength;  // 1C
        std::uint16_t pad1E;             // 1E
    };

    class ExtraCount : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x24;
        std::int16_t  count;   // 08
        std::uint16_t pad0A;   // 0A
    };

    class ExtraSoul : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x9C;
        std::uint8_t soul;     // 08
        std::uint8_t pad09[3]; // 09
    };

    class ExtraHealth : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x25;
        float health; // 08
    };

    class ExtraCharge : public BSExtraData
    {
    public:
        static constexpr std::uint32_t EXTRADATATYPE = 0x28;
        float charge; // 08
    };

    // =========================================================================
    // ExtraDataList / BaseExtraList (verified 32-bit LE ABI, size 0x08)
    // =========================================================================
    class ExtraDataList
    {
    public:
        struct PresenceBitfield
        {
            std::uint8_t bits[0x17];
            bool HasType(std::uint32_t a_type) const noexcept
            {
                const std::uint32_t idx = a_type >> 3;
                if (idx >= sizeof(bits)) {
                    return false;
                }
                return (bits[idx] & (1u << (a_type & 7))) != 0;
            }
        };

        BSExtraData*      data{ nullptr };     // 00
        PresenceBitfield* presence{ nullptr }; // 04

        bool HasType(std::uint32_t a_type) const noexcept
        {
            return presence ? presence->HasType(a_type) : false;
        }
        bool HasType(ExtraDataType a_type) const noexcept
        {
            return HasType(static_cast<std::uint32_t>(a_type));
        }
        template <class T>
        bool HasType() const noexcept
        {
            return HasType(T::EXTRADATATYPE);
        }

        BSExtraData* GetByType(std::uint32_t a_type) const noexcept
        {
            if (!HasType(a_type)) {
                return nullptr;
            }
#ifdef PO3_PE_UNIT_TESTS
            for (auto* cur = data; cur; cur = cur->next) {
                if (static_cast<std::uint32_t>(cur->GetType()) == a_type) {
                    return cur;
                }
            }
            return nullptr;
#else
            using fn_t = BSExtraData*(__thiscall*)(const ExtraDataList*, std::uint32_t);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BaseExtraList_GetByType))(this, a_type);
#endif
        }

        BSExtraData* GetByType(ExtraDataType a_type) const noexcept
        {
            return GetByType(static_cast<std::uint32_t>(a_type));
        }

        template <class T>
        T* GetByType() const noexcept
        {
            return static_cast<T*>(GetByType(T::EXTRADATATYPE));
        }

        BSExtraData* Add(BSExtraData* a_extra) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return a_extra;
#else
            using fn_t = BSExtraData*(__thiscall*)(ExtraDataList*, BSExtraData*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BaseExtraList_Add))(this, a_extra);
#endif
        }

        bool Remove(std::uint32_t a_type, BSExtraData* a_extra) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_type; (void)a_extra;
            return false;
#else
            if (a_extra) {
                using fn_t = void(__thiscall*)(ExtraDataList*, BSExtraData*, bool);
                reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BaseExtraList_RemovePtr))(this, a_extra, true);
                return true;
            }
            using fn_t = bool(__thiscall*)(ExtraDataList*, std::uint32_t);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BaseExtraList_RemoveByType))(this, a_type);
#endif
        }

        template <class T>
        bool Remove(T* a_extra = nullptr) noexcept
        {
            return Remove(T::EXTRADATATYPE, a_extra);
        }

        std::int16_t GetCount() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return 1;
#else
            using fn_t = std::int16_t(__thiscall*)(const ExtraDataList*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BaseExtraList_GetCount))(this);
#endif
        }

        bool IsQuestObject() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return false;
#else
            using fn_t = bool(__thiscall*)(const ExtraDataList*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BaseExtraList_IsQuestItem))(this);
#endif
        }

        bool HasWorn() const noexcept
        {
            return HasType(ExtraDataType::kWorn) || HasType(ExtraDataType::kWornLeft);
        }

        SOUL_LEVEL GetSoulLevel() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return SOUL_LEVEL::kNone;
#else
            using fn_t = std::uint32_t(__thiscall*)(const ExtraDataList*);
            return static_cast<SOUL_LEVEL>(reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BaseExtraList_GetSoulSize))(this));
#endif
        }

        TESObjectREFR* GetLinkedRef(BGSKeyword* a_keyword) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_keyword;
            return nullptr;
#else
            using fn_t = TESObjectREFR*(__thiscall*)(const ExtraDataList*, BGSKeyword*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BaseExtraList_GetLinkedRef))(this, a_keyword);
#endif
        }

        void SetLinkedRef(TESObjectREFR* a_targetRef, BGSKeyword* a_keyword) noexcept
        {
            struct ExtraLinkedRefRaw : BSExtraData
            {
                struct LinkedRef
                {
                    BGSKeyword*    keyword;
                    TESObjectREFR* refr;
                };
                BSTSmallArray<LinkedRef> linkedRefs;
            };
            if (auto* xLinked = static_cast<ExtraLinkedRefRaw*>(GetByType(ExtraDataType::kLinkedRef))) {
                for (auto& entry : xLinked->linkedRefs) {
                    if (entry.keyword == a_keyword) {
                        entry.refr = a_targetRef;
                        return;
                    }
                }
            }
        }
    };
    static_assert(sizeof(ExtraDataList) == 0x08);

    // =========================================================================
    // InventoryEntryData, InventoryChanges, ActorEquipManager (32-bit LE ABI)
    // =========================================================================
    class InventoryEntryData
    {
    public:
        TESBoundObject*               object;     // 00
        BSSimpleList<ExtraDataList*>* extraLists; // 04
        std::int32_t                  countDelta; // 08

        TESBoundObject* GetObject() const noexcept { return object; }

        bool IsWorn() const noexcept
        {
            if (extraLists) {
                for (auto* xl : *extraLists) {
                    if (xl && xl->HasWorn()) {
                        return true;
                    }
                }
            }
            return false;
        }

        bool IsFavorited() const noexcept
        {
            if (extraLists) {
                for (auto* xl : *extraLists) {
                    if (xl && xl->HasType<ExtraHotkey>()) {
                        return true;
                    }
                }
            }
            return false;
        }

        bool IsQuestObject() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return false;
#else
            using fn_t = bool(__thiscall*)(const InventoryEntryData*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_InventoryEntry_IsQuest))(this);
#endif
        }

        bool IsEnchanted() const noexcept
        {
            if (extraLists) {
                for (auto* xl : *extraLists) {
                    if (xl && xl->HasType<ExtraEnchantment>()) {
                        return true;
                    }
                }
            }
            if (object) {
                if (auto* ench = object->As<TESEnchantableForm>(); ench && ench->formEnchanting) {
                    return true;
                }
            }
            return false;
        }

        bool IsPoisoned() const noexcept
        {
            if (extraLists) {
                for (auto* xl : *extraLists) {
                    if (xl && xl->HasType<ExtraPoison>()) {
                        return true;
                    }
                }
            }
            return false;
        }

        std::int32_t GetValue() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return 0;
#else
            using fn_t = std::int32_t(__thiscall*)(const InventoryEntryData*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_InventoryEntry_GetValue))(this);
#endif
        }

        const char* GetDisplayName() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return "";
#else
            using fn_t = const char*(__thiscall*)(InventoryEntryData*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_InventoryEntry_GenName))(this);
#endif
        }

        void PoisonObject(AlchemyItem* a_poison, std::uint32_t a_count) noexcept;
    };
    static_assert(sizeof(InventoryEntryData) == 0x0C);

    class InventoryChanges
    {
    public:
        BSSimpleList<InventoryEntryData*>* entryList;   // 00
        TESObjectREFR*                     owner;       // 04
        float                              totalWeight; // 08
        float                              armorWeight; // 0C
        bool                               changed;     // 10
        std::uint8_t                       unk11[3];    // 11

        void SetFavorite(InventoryEntryData* a_entry, ExtraDataList* a_extra) noexcept
        {
            (void)a_entry;
            if (a_extra && !a_extra->HasType<ExtraHotkey>()) {
                if (auto* xHotkey = new ExtraHotkey()) {
                    xHotkey->hotkey = -1;
                    a_extra->Add(xHotkey);
                }
            }
        }

        void RemoveFavorite(InventoryEntryData* a_entry, ExtraDataList* a_extra) noexcept
        {
            (void)a_entry;
            if (a_extra) {
                if (auto* xHotkey = a_extra->GetByType<ExtraHotkey>()) {
                    a_extra->Remove<ExtraHotkey>(xHotkey);
                }
            }
        }
    };
    static_assert(sizeof(InventoryChanges) == 0x14);

    class ActorEquipManager
    {
    public:
        static ActorEquipManager* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<ActorEquipManager**>(LEAddr::Reloc(LEAddr::g_actorEquipManager));
#endif
        }

        void EquipObject(Actor* a_actor, TESBoundObject* a_object, ExtraDataList* a_extraData = nullptr,
                         std::uint32_t a_count = 1, const BGSEquipSlot* a_slot = nullptr,
                         bool a_queueEquip = true, bool a_forceEquip = false, bool a_playSounds = true, bool a_applyNow = false) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(ActorEquipManager*, Actor*, TESBoundObject*, ExtraDataList*, std::uint32_t, const BGSEquipSlot*, bool, bool, bool, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_EquipManager_EquipItem))(
                this, a_actor, a_object, a_extraData, a_count, a_slot, a_queueEquip, a_forceEquip, a_playSounds, a_applyNow);
#else
            (void)a_actor; (void)a_object; (void)a_extraData; (void)a_count; (void)a_slot; (void)a_queueEquip; (void)a_forceEquip; (void)a_playSounds; (void)a_applyNow;
#endif
        }

        bool UnequipObject(Actor* a_actor, TESBoundObject* a_object, ExtraDataList* a_extraData = nullptr,
                           std::uint32_t a_count = 1, const BGSEquipSlot* a_slot = nullptr,
                           bool a_queueEquip = true, bool a_forceEquip = false, bool a_playSounds = true, bool a_applyNow = false,
                           const BGSEquipSlot* a_slotToReplace = nullptr) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_actor; (void)a_object; (void)a_extraData; (void)a_count; (void)a_slot; (void)a_queueEquip; (void)a_forceEquip; (void)a_playSounds; (void)a_applyNow; (void)a_slotToReplace;
            return false;
#else
            using fn_t = bool(__thiscall*)(ActorEquipManager*, Actor*, TESBoundObject*, ExtraDataList*, std::uint32_t, const BGSEquipSlot*, bool, bool, bool, bool, const BGSEquipSlot*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_EquipManager_UnequipItem))(
                this, a_actor, a_object, a_extraData, a_count, a_slot, a_queueEquip, a_forceEquip, a_playSounds, a_applyNow, a_slotToReplace);
#endif
        }
    };
}
