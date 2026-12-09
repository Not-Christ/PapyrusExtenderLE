#pragma once

#include "LE/RE/Inventory.h"
#include "LE/RE/Graphics.h"

namespace RE
{
    class TESObjectCELL;
    class TESWorldSpace;
    class Projectile;
    class Character;
    class PlayerCharacter;

    // =========================================================================
    // BSHandleRefObject & Animation Graph Holder (verified 32-bit LE ABI)
    // =========================================================================
    class BSHandleRefObject : public NiRefObject
    {
    public:
        std::uint32_t QRefCount() const noexcept { return static_cast<std::uint32_t>(_refCount) & 0x3FFu; }
        bool          IsHandleValid() const noexcept { return (_refCount & 0x400) != 0; }
    };
    static_assert(sizeof(BSHandleRefObject) == 0x08);

    struct BSAnimationGraphEvent
    {
        BSFixedString        tag;
        const TESObjectREFR* holder;
        BSFixedString        payload;
    };

    struct AnimVariableCacheInfo
    {
        union Var
        {
            bool         b;
            std::int32_t i;
            float        f;
        };

        BSFixedString variableName; // 00
        Var*          variable;     // 04
    };
    static_assert(sizeof(AnimVariableCacheInfo) == 0x08);

    struct BSAnimationGraphVariableCache
    {
        BSTArray<AnimVariableCacheInfo> variableCache; // 00
        BSSpinLock                      updateLock;    // 0C
        void*                           graphToCache;  // 14
    };

    class MagicCaster
    {
    public:
        virtual ~MagicCaster() = default;
        BSTArray<std::uint32_t> sounds;           // 04
        ObjectRefHandle         desiredTarget;    // 10
        float                   currentSpellCost; // 14
        float                   castingTimer;     // 18
        MagicItem*              currentSpell;     // 1C
        std::uint32_t           unk20[4];         // 20

        void CastSpellImmediate(MagicItem* a_spell, bool a_noHitEffectArt, TESObjectREFR* a_target,
                                float a_effectiveness, bool a_hostileEffectivenessOnly, float a_magnitudeOverride,
                                Actor* a_blameActor) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            // Verified TESV.exe 1.9.32.0 MagicCaster vtable slot 0x01 (classic-re Systems/Magic.h:16)
            const auto* const* vtbl = *reinterpret_cast<const void* const* const*>(this);
            using fn_t = void(__thiscall*)(MagicCaster*, MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
            reinterpret_cast<fn_t>(vtbl[0x01])(this, a_spell, a_noHitEffectArt, a_target, a_effectiveness, a_hostileEffectivenessOnly, a_magnitudeOverride, a_blameActor);
#else
            (void)a_spell; (void)a_noHitEffectArt; (void)a_target;
            (void)a_effectiveness; (void)a_hostileEffectivenessOnly;
            (void)a_magnitudeOverride; (void)a_blameActor;
#endif
        }
    };
    static_assert(sizeof(MagicCaster) == 0x30);

    class BSAnimationGraphManager
    {
    public:
        virtual ~BSAnimationGraphManager() = default;
        volatile std::int32_t refCount{ 0 }; // 04 (BSIntrusiveRefCounted)
        std::uint8_t          pad08[0x58];

        void IncRef() noexcept { InterlockedIncrement(reinterpret_cast<volatile LONG*>(&refCount)); }
        std::uint32_t DecRef() noexcept { return static_cast<std::uint32_t>(InterlockedDecrement(reinterpret_cast<volatile LONG*>(&refCount))); }
        void ReleaseOnZero() noexcept {}
    };

    class IAnimationGraphManagerHolder
    {
    public:
        virtual ~IAnimationGraphManagerHolder() = default;                                       // 00
        virtual bool NotifyAnimationGraph(const BSFixedString&) { return false; }                // 01
        virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>&) const { return false; } // 02
        virtual bool SetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>&) { return false; }       // 03
        virtual bool PopulateGraphNodesToTarget(void*) { return false; }                         // 04
        virtual bool ConstructAnimationGraph(void*) { return false; }                            // 05
        virtual void Unk_06() {}                                                                 // 06
        virtual void Unk_07() {}                                                                 // 07
        virtual bool SetupAnimEventSinks(void*) { return false; }                                // 08
        virtual void Unk_09() {}                                                                 // 09
        virtual bool CreateAnimationChannels(void*) { return false; }                            // 0A
        virtual void PostCreateAnimationGraphManager(void*) {}                                   // 0B
        virtual void Unk_0C() {}                                                                 // 0C
        virtual void PostChangeAnimationManager(void*, void*) {}                                 // 0D
        virtual void Unk_0E() {}                                                                 // 0E
        virtual std::uint32_t GetGraphVariableCacheSize() const { return 0; }                    // 0F
        virtual bool GetGraphVariableFloat(const BSFixedString&, float&) const { return false; } // 10
        virtual bool GetGraphVariableInt(const BSFixedString&, std::int32_t&) const { return false; } // 11
        virtual bool GetGraphVariableBool(const BSFixedString&, bool&) const { return false; }   // 12

        bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_out) const
        {
            return GetAnimationGraphManagerImpl(a_out);
        }
    };
    static_assert(sizeof(IAnimationGraphManagerHolder) == 0x04);

    struct BGSActorCause
    {
        ActorHandle   actor;       // 00
        NiPoint3      origin;      // 04
        std::uint32_t actorCauseID;// 10
        volatile std::int32_t refCount; // 14

        void IncRef() noexcept { InterlockedIncrement(reinterpret_cast<volatile LONG*>(&refCount)); }
        void DecRef() noexcept { InterlockedDecrement(reinterpret_cast<volatile LONG*>(&refCount)); }
    };

    // =========================================================================
    // TESObjectREFR (verified 32-bit LE ABI, size 0x54)
    // =========================================================================
    class TESObjectREFR : public TESForm,
                          public BSHandleRefObject,
                          public BSTEventSink<BSAnimationGraphEvent>,
                          public IAnimationGraphManagerHolder
    {
    public:
        static constexpr auto FORMTYPE = FormType::Reference;

        struct LoadedRefData
        {
            std::uint32_t unk00[8]; // 00
            NiNode*       data3D;   // 20
        };

        // Virtuals starting at 0x3B (TESObjectREFR vtable)
        virtual void           Predestroy() {}                                                        // 3B
        virtual BGSLocation*   GetEditorLocation1() const { return nullptr; }                         // 3C
        virtual bool           GetEditorLocation2(NiPoint3&, NiPoint3&, TESForm*&, std::int32_t) { return false; } // 3D
        virtual void           ForceEditorLocation(BGSLocation*) {}                                   // 3E
        virtual void           Update3DPosition(bool) {}                                              // 3F
        virtual void           UpdateSoundCallBack(bool) {}                                           // 40
        virtual bool           SetDialogueWithPlayer(bool, bool, TESTopicInfo*) { return false; }     // 41
        virtual void           Unk_42() {}                                                            // 42
        virtual bool           GetFullLODRef() const { return false; }                                // 43
        virtual void           SetFullLODRef(bool) {}                                                 // 44
        virtual void*          GetSequencer() const { return nullptr; }                               // 45
        virtual bool           QCanUpdateSync() const { return true; }                                // 46
        virtual bool           GetAllowPromoteToPersistent() const { return true; }                   // 47
        virtual bool           HasKeywordHelper(const BGSKeyword*) const { return false; }            // 48
        virtual TESPackage*    CheckForCurrentAliasPackage() { return nullptr; }                      // 49
        virtual BGSScene*      GetCurrentScene() const { return nullptr; }                            // 4A
        virtual void           SetCurrentScene(BGSScene*) {}                                          // 4B
        virtual bool           UpdateInDialogue(void*, bool) { return false; }                        // 4C
        virtual void*          GetExclusiveBranch() const { return nullptr; }                         // 4D
        virtual void           SetExclusiveBranch(void*) {}                                           // 4E
        virtual void           PauseCurrentDialogue() {}                                              // 4F
        virtual void           SetActorCause(BGSActorCause*) {}                                       // 50
        virtual BGSActorCause* GetActorCause() const { return nullptr; }                              // 51
        virtual NiPoint3       GetStartingAngle() const { return {}; }                                // 52
        virtual NiPoint3       GetStartingLocation() const { return {}; }                             // 53
        virtual void           SetStartingPosition(const NiPoint3&) {}                                // 54
        virtual void           UpdateRefLight() {}                                                    // 55
        virtual ObjectRefHandle RemoveItem(TESBoundObject*, std::int32_t, std::uint32_t, ExtraDataList*, TESObjectREFR*, const NiPoint3*, const NiPoint3*) { return {}; } // 56
        virtual bool           AddWornItem(TESBoundObject*, std::int32_t, bool, std::uint32_t, std::uint32_t) { return false; } // 57
        virtual void           DoTrap1(void*) {}                                                      // 58
        virtual void           DoTrap2(void*, void*) {}                                               // 59
        virtual void           AddObjectToContainer(TESBoundObject*, ExtraDataList*, std::int32_t, TESObjectREFR*) {} // 5A
        virtual NiPoint3       GetLookingAtLocation() const { return {}; }                            // 5B
        virtual MagicCaster*   GetMagicCaster(MagicSystem::CastingSource) { return nullptr; }         // 5C
        virtual MagicTarget*   GetMagicTarget() { return nullptr; }                                   // 5D
        virtual bool           IsChild() const { return false; }                                      // 5E
        virtual TESActorBase*  GetTemplateActorBase() { return nullptr; }                             // 5F
        virtual void           SetTemplateActorBase(TESActorBase*) {}                                 // 60
        virtual BSFaceGenNiNode* GetFaceNodeSkinned() { return nullptr; }                             // 61
        virtual BSFaceGenNiNode* GetFaceNode() { return nullptr; }                                    // 62
        virtual void*          GetFaceGenAnimationData() { return nullptr; }                          // 63
        virtual bool           ClampToGround() { return false; }                                      // 64
        virtual bool           DetachHavok(NiAVObject*) { return false; }                             // 65
        virtual void           InitHavok() {}                                                         // 66
        virtual void           Unk_67() {}                                                            // 67
        virtual void           Unk_68() {}                                                            // 68
        virtual void           Unk_69() {}                                                            // 69
        virtual NiAVObject*    Load3D(bool) { return nullptr; }                                       // 6A
        virtual void           Release3DRelatedData() {}                                              // 6B
        virtual void           Set3D(NiAVObject*, bool) {}                                            // 6C
        virtual bool           ShouldBackgroundClone() const { return false; }                        // 6D
        virtual void           Unk_6E() {}                                                            // 6E
        virtual NiNode*        Get3D1(bool a_firstPerson) const { (void)a_firstPerson; return nullptr; } // 6F
        virtual NiNode*        Get3D2() const { return nullptr; }                                     // 70
        virtual bool           Is3RDModelShown() const { return true; }                               // 71
        virtual void           Unk_72() {}                                                            // 72
        virtual NiPoint3       GetBoundMin() const { return {}; }                                     // 73
        virtual NiPoint3       GetBoundMax() const { return {}; }                                     // 74
        virtual void*          Unk_75() { return nullptr; }                                           // 75
        virtual bool           InitNonNPCAnimation(NiNode&) { return false; }                         // 76
        virtual bool           CheckAndFixSkinAndBoneOrder(NiNode&) { return false; }                 // 77
        virtual void           ModifyAnimationUpdateData(void*) {}                                    // 78
        virtual bool           ShouldSaveAnimationOnUnloading() const { return false; }               // 79
        virtual bool           ShouldSaveAnimationOnSaving() const { return false; }                  // 7A
        virtual bool           ShouldPerformRevert() const { return false; }                          // 7B
        virtual bool           UpdateAnimation(float) { return true; }                                // 7C
        virtual void           Unk_7D() {}                                                            // 7D
        virtual void*          GetBiped1(bool) const { return nullptr; }                              // 7E
        virtual void*          GetBiped2() const { return nullptr; }                                  // 7F
        virtual void           SetBiped(void*) {}                                                     // 80
        virtual void           Unk_81() {}                                                            // 81
        virtual void           Unk_82() {}                                                            // 82
        virtual void           Unk_83() {}                                                            // 83
        virtual void           SetObjectReference(TESBoundObject*) {}                                 // 84
        virtual void           MoveHavok(bool) {}                                                     // 85
        virtual void           GetLinearVelocity(NiPoint3&) const {}                                  // 86
        virtual void           SetActionComplete(bool) {}                                             // 87
        virtual void           SetMovementComplete(bool) {}                                           // 88
        virtual void           Disable() {}                                                           // 89
        virtual void           ResetInventory(bool) {}                                                // 8A
        virtual void*          Unk_8B() { return nullptr; }                                           // 8B
        virtual void           Unk_8C() {}                                                            // 8C
        virtual NiAVObject*    GetCurrent3D() const { return nullptr; }                               // 8D
        virtual void*          AsExplosion() { return nullptr; }                                      // 8E
        virtual Projectile*    AsProjectile() { return nullptr; }                                     // 8F
        virtual bool           OnAddCellPerformQueueReference(TESObjectCELL&) const { return true; }  // 90
        virtual void           DoMoveToHigh() {}                                                      // 91
        virtual void           TryMoveToMiddleLow() {}                                                // 92
        virtual bool           TryChangeSkyCellActorsProcessLevel() { return false; }                 // 93
        virtual void           Unk_94() {}                                                            // 94
        virtual void           Unk_95() {}                                                            // 95
        virtual void           Unk_96() {}                                                            // 96
        virtual TESObjectCELL* GetSaveParentCell() const { return parentCell; }                       // 97
        virtual void           SetParentCell(TESObjectCELL*) {}                                       // 98
        virtual bool           IsDead(bool a_notEssential = true) const { (void)a_notEssential; return false; } // 99
        virtual void*          CreateAnimNoteReceiver() { return nullptr; }                           // 9A
        virtual void*          GetAnimNoteReceiver() { return nullptr; }                              // 9B
        virtual bool           Unk_9C(std::uint32_t, std::uint32_t, std::uint32_t) { return false; }  // 9C
        virtual bool           Unk_9D(std::uint32_t, std::uint32_t, std::uint32_t) { return false; }  // 9D
        virtual void*          Unk_9E() { return nullptr; }                                           // 9E
        virtual void*          GetDecalGroup() const { return nullptr; }                              // 9F
        virtual void           Unk_A0(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}  // A0
        virtual void           Unk_A1(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {}  // A1

        // @members (verified 32-bit LE offsets)
        TESBoundObject* baseForm;      // 24
        NiPoint3        angle;         // 28
        NiPoint3        position;      // 34
        TESObjectCELL*  parentCell;    // 40
        LoadedRefData*  loadedData;    // 44
        ExtraDataList   extraList;     // 48
        std::uint32_t   refScaleAndFlags; // 50

        TESBoundObject* GetBaseObject() const noexcept { return baseForm; }
        TESBoundObject* GetObjectReference() const noexcept { return baseForm; }
        TESObjectCELL*  GetParentCell() const noexcept { return parentCell; }
        const NiPoint3& GetPosition() const noexcept { return position; }
        const NiPoint3& GetAngle() const noexcept { return angle; }
        float           GetAngleX() const noexcept { return angle.x; }
        float           GetAngleY() const noexcept { return angle.y; }
        float           GetAngleZ() const noexcept { return angle.z; }
        NiNode*         Get3D() const noexcept { return Get3D2(); }
        NiNode*         Get3D(bool a_firstPerson) const noexcept { return Get3D1(a_firstPerson); }
        bool            Is3DLoaded() const noexcept { return Get3D2() != nullptr; }

        ObjectRefHandle CreateRefHandle() noexcept
        {
            return ObjectRefHandle(this);
        }
        ObjectRefHandle GetHandle() noexcept
        {
            return ObjectRefHandle(this);
        }

        const char* GetDisplayFullName() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return "";
#else
            using fn_t = const char*(__thiscall*)(TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_GetRefName))(this);
#endif
        }

        float GetScale() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return 1.0f;
#else
            using fn_t = float(__thiscall*)(const TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_GetScale))(this);
#endif
        }

        float GetWeight() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return 0.0f;
#else
            using fn_t = float(__thiscall*)(const TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_GetWeight))(this);
#endif
        }

        TESWorldSpace* GetWorldspace() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            using fn_t = TESWorldSpace*(__thiscall*)(const TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_GetWorldSpace))(this);
#endif
        }

        BGSLocation* GetCurrentLocation() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            using fn_t = BGSLocation*(__thiscall*)(const TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_GetCurLoc))(this);
#endif
        }

        TESForm* GetOwner() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            using fn_t = TESForm*(__thiscall*)(const TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_GetOwner))(this);
#endif
        }

        ExtraLock::REFR_LOCK* GetLock() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            using fn_t = ExtraLock::REFR_LOCK*(__thiscall*)(const TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_GetLockState))(this);
#endif
        }

        bool IsLocked() const noexcept
        {
            auto* l = GetLock();
            return l && l->IsLocked();
        }

        std::int32_t GetLockLevel() const noexcept
        {
            auto* l = GetLock();
            return l ? l->GetLockLevel(this) : 0;
        }

        InventoryChanges* GetInventoryChanges(bool a_noInit = false) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_noInit;
            return nullptr;
#else
            using fn_t = InventoryChanges*(__cdecl*)(TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(a_noInit ? LEAddr::Fn_InventoryChanges_Get : LEAddr::Fn_InventoryChanges_GetOrCreate))(this);
#endif
        }

        TESContainer* GetContainer() const noexcept
        {
            return baseForm ? baseForm->As<TESContainer>() : nullptr;
        }

        bool IsQuestObject() const noexcept { return extraList.IsQuestObject(); }
        bool HasQuestObject() const noexcept { return IsQuestObject(); }
        std::uint16_t GetCalcLevel(bool a_adjustLevel = false) const noexcept
        {
            (void)a_adjustLevel;
#ifdef PO3_PE_UNIT_TESTS
            return 1;
#else
            using fn_t = std::uint16_t(__thiscall*)(const TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_GetLevel))(this);
#endif
        }

        using InventoryItemMap = std::map<TESBoundObject*, std::pair<std::int32_t, std::unique_ptr<InventoryEntryData>>>;
        InventoryItemMap GetInventory(std::function<bool(TESBoundObject&)> a_filter = [](TESBoundObject&) { return true; });
        bool IsPointSubmergedMoreThan(const NiPoint3& a_pos, TESObjectCELL* a_cell, float a_waterLevel) const noexcept;
        bool IsOffLimits() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return false;
#else
            using fn_t = bool(__thiscall*)(const TESObjectREFR*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_IsOffLimits))(this);
#endif
        }

        bool HasKeyword(const BGSKeyword* a_keyword) const noexcept { return HasKeywordHelper(a_keyword); }
        bool HasKeywordByEditorID(std::string_view a_editorID) const noexcept;
        bool IsLimbGone(std::int32_t a_limb) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_limb;
            return false;
#else
            using fn_t = bool(__thiscall*)(const TESObjectREFR*, std::int32_t);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_IsLimbSevered))(this, a_limb);
#endif
        }

        void SetPosition(const NiPoint3& a_pos) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            NiPoint3 tmp = a_pos;
            using fn_t = void(__thiscall*)(TESObjectREFR*, NiPoint3*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_SetPos))(this, &tmp);
#else
            position = a_pos;
#endif
        }

        void SetAngle(const NiPoint3& a_rot) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            NiPoint3 tmp = a_rot;
            using fn_t = void(__thiscall*)(TESObjectREFR*, NiPoint3*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESObjectREFR_SetRot))(this, &tmp);
#else
            angle = a_rot;
#endif
        }

        bool IsHarvested() const noexcept { return (formFlags & 0x2000u) != 0; }
        void SetHarvested(bool a_harvested) noexcept
        {
            if (a_harvested) {
                formFlags |= 0x2000u;
            } else {
                formFlags &= ~0x2000u;
            }
        }
    };
    static_assert(sizeof(TESObjectREFR) == 0x54);

    // =========================================================================
    // ActorState, AIProcess, HitData (verified 32-bit LE ABI)
    // =========================================================================
    class ActorState
    {
    public:
        virtual ~ActorState() = default;
        std::uint32_t flags04; // 04
        std::uint32_t flags08; // 08

        bool IsRunning() const noexcept { return (flags04 & 0x40) != 0; }
        bool IsWalking() const noexcept { return (flags04 & 0x80) != 0; }
        bool IsSprinting() const noexcept { return (flags04 & 0x100) != 0; }
        bool IsSneaking() const noexcept { return (flags04 & 0x200) != 0; }
        bool IsSwimming() const noexcept { return (flags04 & 0x400) != 0; }
        bool IsWeaponDrawn() const noexcept { return ((flags08 >> 5) & 7) >= 3; }
        bool IsBleedingOut() const noexcept { const auto s = (flags04 >> 21) & 0xF; return s == 7 || s == 8; }
        bool IsUnconscious() const noexcept { return (flags04 & 0x01E00000) == 0x00600000; }
        std::uint32_t GetSitSleepState() const noexcept { return (flags04 >> 14) & 0xF; }
        std::uint32_t GetFlyingState() const noexcept { return (flags04 >> 18) & 7; }
        ACTOR_LIFE_STATE GetLifeState() const noexcept { return static_cast<ACTOR_LIFE_STATE>((flags04 >> 21) & 0xF); }
        KNOCK_STATE_ENUM GetKnockState() const noexcept { return static_cast<KNOCK_STATE_ENUM>((flags04 >> 25) & 7); }
        std::uint32_t GetAttackState() const noexcept { return (flags04 >> 28) & 0xF; }
    };
    static_assert(sizeof(ActorState) == 0x0C);

    struct CommandedActorData
    {
        ActorHandle   commandedActor; // 00
        ActiveEffect* activeEffect;   // 04
        std::uint32_t unk08;          // 08
    };
    static_assert(sizeof(CommandedActorData) == 0x0C);

    class MiddleHighProcessData
    {
    public:
        std::uint8_t                    pad00[0xE0];
        BSFaceGenNiNode*                faceNode;               // E0
        std::uint8_t                    padE4[0xF8 - 0xE4];
        BSSimpleList<ActiveEffect*>*    activeEffects;          // F8
        std::uint32_t                   animGraphMgr;           // FC
        BSAnimationGraphVariableCache*  animationVariableCache; // 100
        std::uint8_t                    pad104[0x110 - 0x104];
        BSTArray<CommandedActorData>    commandedActors;        // 110
        std::uint8_t                    pad11C[0x138 - 0x11C];
        ObjectRefHandle                 occupiedFurniture;      // 138
        std::uint8_t                    pad13C[0x144 - 0x13C];
        InventoryEntryData*             bothHands;              // 144
        TESIdleForm*                    currentIdle;            // 148
        std::uint8_t                    pad14C[0x15C - 0x14C];
        bhkCharacterController*         charController;         // 15C
        std::uint8_t                    pad160[0x1B4 - 0x160];
        float                           alphaMult;              // 1B4
        float                           scriptRefractPower;     // 1B8
        std::uint8_t                    pad1BC[0x209 - 0x1BC];
        bool                            soulTrapped;            // 209 (verified classic-re Actor.h:256)
        std::uint8_t                    pad20A[0x216 - 0x20A];
        bool                            inDeferredKill;         // 216
        std::uint8_t                    pad217;                 // 217
    };
    static_assert(offsetof(MiddleHighProcessData, occupiedFurniture) == 0x138);
    static_assert(offsetof(MiddleHighProcessData, currentIdle) == 0x148);
    static_assert(offsetof(MiddleHighProcessData, alphaMult) == 0x1B4);
    static_assert(offsetof(MiddleHighProcessData, scriptRefractPower) == 0x1B8);
    static_assert(offsetof(MiddleHighProcessData, soulTrapped) == 0x209);
    static_assert(offsetof(MiddleHighProcessData, inDeferredKill) == 0x216);

    class HighProcessData
    {
    public:
        std::uint8_t  pad00[0x64];
        Actor*        userData;        // 64
        std::uint8_t  pad68[0x198 - 0x68];
        BSFixedString dialogueText;    // 198
        std::uint8_t  pad19C[0x2C8 - 0x19C];
        float         lightLevel;      // 2C8
    };
    static_assert(offsetof(HighProcessData, lightLevel) == 0x2C8);

    class AIProcess
    {
    public:
        struct PackageData
        {
            TESPackage*   package;    // 00
            void*         customData; // 04
            void*         unk08;      // 08
            std::int32_t  unk0C;      // 0C
            float         unk10;      // 10
            std::uint32_t unk14;      // 14
            std::uint16_t unk18;      // 18
            std::uint8_t  unk1A;      // 1A
            std::uint8_t  unk1B;      // 1B
        };

        std::uint32_t          unk00;             // 00
        MiddleHighProcessData* middleHigh;        // 04
        HighProcessData*       high;              // 08
        PackageData            currentPackage;    // 0C
        float                  pad28;             // 28
        std::uint32_t          unk2C;             // 2C
        void*                  cachedValues;      // 30
        std::uint32_t          unk34[8];          // 34
        float                  deathTime;         // 54
        std::uint32_t          unk58;             // 58
        BSTArray<void*>        forms;             // 5C
        TESForm*               equippedObjects[2];// 68 (0=left, 1=right)
        TESForm*               unk70;             // 70
        std::uint32_t          unk74[7];          // 74
        TESTopic*              topic;             // 90
        std::uint32_t          unk94;             // 94
        std::uint8_t           processLevel;      // 98
        std::uint8_t           unk99;             // 99
        std::uint8_t           unk9A;             // 9A
        std::int8_t            detectionState;    // 9B
        std::uint8_t           unk9C[4];          // 9C

        Actor* GetUserData() const noexcept { return high ? high->userData : nullptr; }
        TESPackage* GetRunningPackage() const noexcept { return currentPackage.package; }
        TESForm* GetEquippedLeftHand() const noexcept { return equippedObjects[0]; }
        TESForm* GetEquippedRightHand() const noexcept { return equippedObjects[1]; }
        float GetActorAlpha() const noexcept { return middleHigh ? middleHigh->alphaMult : 1.0f; }
        float GetActorRefraction() const noexcept { return middleHigh ? middleHigh->scriptRefractPower : 0.0f; }
        void SetActorRefraction(float a_val) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(AIProcess*, float);
            reinterpret_cast<fn_t>(LEAddr::Reloc(0x0071FA00))(this, a_val);
#else
            if (middleHigh) middleHigh->scriptRefractPower = a_val;
#endif
        }

        NiAVObject* GetMagicNode(const NiPointer<class BipedAnim>& a_biped) const noexcept;
        NiAVObject* GetWeaponNode(const NiPointer<class BipedAnim>& a_biped) const noexcept;
    };
    static_assert(offsetof(AIProcess, equippedObjects) == 0x68);
    static_assert(sizeof(AIProcess) == 0xA0);

    class HitData
    {
    public:
        enum class Flag : std::uint32_t
        {
            kNone = 0,
            kBlocked = 1 << 0,
            kBlockWithWeapon = 1 << 1,
            kBlockCandidate = 1 << 2,
            kCritical = 1 << 3,
            kCriticalOnDeath = 1 << 4,
            kFatal = 1 << 5,
            kDismemberLimb = 1 << 6,
            kExplodeLimb = 1 << 7,
            kCrippleLimb = 1 << 8,
            kDisarm = 1 << 9,
            kDisableWeapon = 1 << 10,
            kSneakAttack = 1 << 11,
            kIgnoreCritical = 1 << 12,
            kPredictDamage = 1 << 13,
            kPredictBaseDamage = 1 << 14,
            kBash = 1 << 15,
            kTimedBash = 1 << 16,
            kPowerAttack = 1 << 17,
            kMeleeAttack = 1 << 18,
            kRicochet = 1 << 19,
            kExplosion = 1 << 20
        };

        NiPoint3                          hitPosition;       // 00
        NiPoint3                          hitDirection;      // 0C
        ActorHandle                       aggressor;         // 18
        ActorHandle                       target;            // 1C
        ObjectRefHandle                   sourceRef;         // 20
        void*                             attackData;        // 24
        TESObjectWEAP*                    weapon;            // 28
        SpellItem*                        criticalEffect;    // 2C
        SpellItem*                        attackDataSpell;   // 30
        void*                             attackDataVFX;     // 34
        float                             totalDamage;       // 38
        float                             physicalDamage;    // 3C
        float                             targetedDamage;    // 40
        float                             percentBlocked;    // 44
        float                             resistedPhysicalDamage; // 48
        float                             resistedTypedDamage;    // 4C
        float                             stagger;           // 50
        float                             sneakAttackBonus;  // 54
        float                             bonusHealthDamageMult; // 58
        float                             pushBack;          // 5C
        float                             reflectedDamage;   // 60
        float                             criticalDamageMult;// 64
        REX::EnumSet<Flag, std::uint32_t> flags;             // 68
        void*                             equipWeapon;       // 6C
        void*                             skill;             // 70
        std::uint32_t                     damageLimb;        // 74
    };
    static_assert(offsetof(HitData, flags) == 0x68);

    // =========================================================================
    // CombatGroup, CombatInventory, CombatController, BipedAnim (verified LE ABI)
    // =========================================================================
    struct CombatInventory
    {
        std::uint8_t pad00[0x114];
        bool         dirty; // 114
    };

    struct CombatMember
    {
        ActorHandle  memberHandle; // 00
        std::uint8_t pad04[0x24];  // 04
    };

    struct CombatTarget
    {
        ActorHandle  targetHandle; // 00
        std::uint8_t pad04[0x34];  // 04
    };

    struct CombatGroup
    {
        std::uint32_t          groupID;    // 00
        std::uint32_t          groupIndex; // 04
        BSTArray<CombatTarget> targets;    // 08
        BSTArray<CombatMember> members;    // 14
    };

    class CombatController
    {
    public:
        CombatGroup*     combatGroup; // 00 (verified classic-re Struct007AF7A0::unk00)
        std::uint32_t    unk04;       // 04
        CombatInventory* inventory;   // 08 (verified classic-re Struct007AF7A0::unk08)
    };

    // Verified 32-bit LE ActorWeightData (skyrim-classic-re ActorWeightData.h)
    struct BipedObject
    {
        TESForm*             item;       // 00
        TESObjectARMA*       addon;      // 04
        TESModelTextureSwap* model;      // 08
        BGSTextureSet*       textureSet; // 0C
        NiPointer<NiNode>    partClone;  // 10
        void*                unk14;      // 14
        std::uint8_t         unk18;      // 18
        std::uint8_t         pad19[3];   // 19
        void*                unk1C;      // 1C
    };
    static_assert(sizeof(BipedObject) == 0x20);

    class BipedAnim
    {
    public:
        volatile std::int32_t refCount;       // 00
        NiNode*               root;           // 04
        BipedObject           objects[0x2A];  // 08
        BipedObject           bufferedObjects[0x2A]; // 548
        ObjectRefHandle       actorRef;       // A88

        void IncRef() noexcept { InterlockedIncrement(reinterpret_cast<volatile LONG*>(&refCount)); }
        void DecRef() noexcept { InterlockedDecrement(reinterpret_cast<volatile LONG*>(&refCount)); }
    };
    static_assert(offsetof(BipedAnim, objects) == 0x08);
    static_assert(offsetof(BipedAnim, actorRef) == 0xA88);

    // =========================================================================
    // Actor, Character, PlayerCharacter (verified 32-bit LE ABI)
    // =========================================================================
    struct BSTransformDeltaEvent {};
    struct bhkCharacterMoveFinishEvent {};
    class IPostAnimationChannelUpdateFunctor
    {
    public:
        virtual ~IPostAnimationChannelUpdateFunctor() = default;
        virtual void DoPostAnimationChannelUpdate() {}
    };

    class Actor : public TESObjectREFR,
                  public MagicTarget,
                  public ActorValueOwner,
                  public ActorState,
                  public BSTEventSink<BSTransformDeltaEvent>,
                  public BSTEventSink<bhkCharacterMoveFinishEvent>,
                  public IPostAnimationChannelUpdateFunctor
    {
    public:
        static constexpr auto FORMTYPE = FormType::ActorCharacter;
        static constexpr std::uintptr_t VTABLE_ADDR = LEAddr::Vtbl_Actor;

        enum class BOOL_BITS : std::uint32_t
        {
            kNone = 0,
            kDelayUpdateScenegraph = 1u << 0,
            kProcessMe = 1u << 1,
            kMurderAlarm = 1u << 2,
            kHasSceneExtra = 1u << 3,
            kHeadingFixed = 1u << 4,
            kSpeakingDone = 1u << 5,
            kIgnoreChangeAnimArchetype = 1u << 6,
            kSoundFileDone = 1u << 7,
            kVoiceFileDone = 1u << 8,
            kInWater = 1u << 9,
            kIgnoreRagdollCollision = 1u << 10,
            kParalyzed = 1u << 15,
            kDead = 1u << 16,
            kSetOnDeath = 1u << 17,
            kPlayerTeammate = 1u << 26,
            kGuard = 1u << 30
        };

        enum class BOOL_FLAGS : std::uint32_t
        {
            kNone = 0,
            kHasInteraction = 1u << 1,
            kCanDoFavor = 1u << 7,
            kTrespassing = 1u << 12,
            kIsInKillMove = 1u << 14,
            kAttackedByAllActors = 1u << 15,
            kCommandedActor = 1u << 16,
            kEssential = 1u << 18,
            kProtected = 1u << 19
        };

        class ForEachSpellVisitor
        {
        public:
            virtual ~ForEachSpellVisitor() = default;
            virtual BSContainer::ForEachResult Visit(SpellItem* a_spell) = 0;
        };

        // @members (verified 32-bit LE offsets)
        REX::EnumSet<BOOL_BITS, std::uint32_t>            boolBits;            // 07C
        float                                             updateTargetTimer;   // 080
        REX::TEnum<ACTOR_CRITICAL_STAGE, std::uint32_t>   criticalStage;       // 084
        AIProcess*                                        currentProcess;      // 088
        ObjectRefHandle                                   dialogueItemTarget;  // 08C
        ActorHandle                                       currentCombatTarget; // 090
        ActorHandle                                       myKiller;            // 094
        std::uint32_t                                     unk098[(0x0B4 - 0x098) >> 2]; // 098
        NiPoint3                                          editorLocCoord;      // 0B4
        float                                             editorLocRot;        // 0C0
        std::uint32_t                                     unk0C4;              // 0C4
        BGSLocation*                                      editorLocation;      // 0C8
        void*                                             actorMover;          // 0CC
        void*                                             movementController;  // 0D0
        std::uint32_t                                     pad0D4;              // 0D4
        CombatController*                                 combatController;    // 0D8
        std::uint32_t                                     pad0DC[(0x0FC - 0x0DC) >> 2]; // 0DC
        BSTSmallArray<SpellItem*>                         addedSpells;         // 0FC
        MagicCaster*                                      magicCasters[4];     // 108
        MagicItem*                                        selectedSpells[4];   // 118
        TESForm*                                          selectedPower;       // 128
        std::uint32_t                                     unk12C;              // 12C
        TESRace*                                          race;                // 130
        float                                             equippedWeight;      // 134
        REX::EnumSet<BOOL_FLAGS, std::uint32_t>           boolFlags;           // 138
        std::uint32_t                                     unk13C[4];           // 13C
        std::uint32_t                                     unk14C;              // 14C
        std::uint32_t                                     unk150[12];          // 150
        std::uint32_t                                     unk180[2];           // 180
        BipedAnim*                                        actorWeightData;     // 188
        std::uint32_t                                     unk18C[(0x19C - 0x18C) >> 2]; // 18C

        TESNPC*   GetActorBase() const noexcept { return static_cast<TESNPC*>(baseForm); }
        TESRace*  GetRace() const noexcept { return race ? race : (GetActorBase() ? GetActorBase()->race : nullptr); }
        AIProcess* GetCurrentProcess() const noexcept { return currentProcess; }
        MiddleHighProcessData* GetMiddleHighProcess() const noexcept { return currentProcess ? currentProcess->middleHigh : nullptr; }
        CombatGroup* GetCombatGroup() const noexcept { return combatController ? combatController->combatGroup : nullptr; }
        NiPointer<BipedAnim> GetCurrentBiped() const noexcept
        {
            return NiPointer<BipedAnim>(actorWeightData);
        }
        bhkCharacterController* GetCharController() const noexcept
        {
            return (currentProcess && currentProcess->middleHigh) ? currentProcess->middleHigh->charController : nullptr;
        }
        bool IsInFaction(const TESFaction* a_faction) const noexcept;
        bool IsCasting(MagicItem* a_spell) const noexcept;
        bool DoDamage(float a_damage, Actor* a_source, bool a_noKill = false) noexcept;
        bool IsPowerAttacking() const noexcept;
        bool CanOfferServices() const noexcept;
        TESFaction* GetVendorFaction() const noexcept;
        bool GetMount(NiPointer<Actor>& a_out) const noexcept;
        bool GetMountedBy(NiPointer<Actor>& a_out) const noexcept;
        float GetEquippedWeight() const noexcept { return GetEquippedItemsWeight(); }
        float GetHeading(bool a_ignoreRaceSettings = false) const noexcept;
        float GetAimAngle() const noexcept;
        float GetAimHeading() const noexcept;
        void  Unk_117(NiPoint3& a_pos) noexcept;
        void  Unk_A0(NiAVObject* a_node, float& a_angleX, float& a_angleZ, NiPoint3& a_origin) const noexcept;
        void  AddDeathItems() noexcept {}
        void  DeselectSpell(SpellItem* a_spell) noexcept;
        void  SetRefraction(bool a_enable, float a_refraction) noexcept;
        void  UpdateAlpha() noexcept;
        void  SetAlpha(float a_alpha = 1.0f) noexcept;
        ActorPtr GetCommandingActor() const noexcept;
        TESAmmo* GetCurrentAmmo() const noexcept;
        InventoryEntryData* GetEquippedEntryData(bool a_leftHand) const noexcept;
        TESObjectARMO* GetSkin(BIPED_MODEL::BipedObjectSlot a_slot = BIPED_MODEL::BipedObjectSlot::kNone) const noexcept;
        TESObjectARMO* GetWornArmor(FormID a_formID) const noexcept;
        TESObjectARMO* GetWornArmor(BIPED_MODEL::BipedObjectSlot a_slot) const noexcept;
        NiAVObject*    GetHeadPartObject(BGSHeadPart::HeadPartType a_type) const noexcept;

        template <class F>
        void VisitArmorAddon(TESObjectARMO* a_armor, TESObjectARMA* a_arma, F&& a_fn)
        {
            if (!a_armor || !a_arma) {
                return;
            }
            char nodeName[260]{};
            a_arma->GetNodeName(nodeName, this, a_armor, -1.0f);
            BSFixedString fsName(nodeName);
            NiNode* roots[2] = { Get3D(false), Get3D(true) };
            if (roots[1] == roots[0]) {
                roots[1] = nullptr;
            }
            for (int i = 0; i < 2; ++i) {
                if (roots[i]) {
                    if (auto* obj = roots[i]->GetObjectByNameSafe(fsName)) {
                        if constexpr (std::is_same_v<decltype(a_fn(i == 1, *obj)), bool>) {
                            if (!a_fn(i == 1, *obj)) {
                                return;
                            }
                        } else {
                            a_fn(i == 1, *obj);
                        }
                    }
                }
            }
        }
        bool IsInWater() const noexcept { return boolBits.any(BOOL_BITS::kInWater); }
        bool IsPlayerTeammate() const noexcept { return boolBits.any(BOOL_BITS::kPlayerTeammate); }
        bool IsGuard() const noexcept { return boolBits.any(BOOL_BITS::kGuard); }
        bool IsCommandedActor() const noexcept { return boolFlags.any(BOOL_FLAGS::kCommandedActor); }
        bool IsEssential() const noexcept { return boolFlags.any(BOOL_FLAGS::kEssential); }
        bool IsProtected() const noexcept { return boolFlags.any(BOOL_FLAGS::kProtected); }
        bool IsInKillMove() const noexcept { return boolFlags.any(BOOL_FLAGS::kIsInKillMove); }
        bool IsTrespassing() const noexcept { return boolFlags.any(BOOL_FLAGS::kTrespassing); }
        bool IsSneaking() const noexcept { return ActorState::IsSneaking(); }
        bool IsSwimming() const noexcept { return ActorState::IsSwimming(); }
        bool IsRunning() const noexcept { return ActorState::IsRunning(); }

        TESForm* GetEquippedObject(bool a_leftHand) const noexcept
        {
            if (!currentProcess) {
                return nullptr;
            }
            return a_leftHand ? currentProcess->GetEquippedLeftHand() : currentProcess->GetEquippedRightHand();
        }

        bool HasSpell(SpellItem* a_spell) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_spell;
            return false;
#else
            using fn_t = bool(__thiscall*)(const Actor*, SpellItem*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_HasSpell))(this, a_spell);
#endif
        }

        bool AddSpell(SpellItem* a_spell) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_spell;
            return false;
#else
            using fn_t = bool(__thiscall*)(Actor*, SpellItem*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_AddSpell))(this, a_spell);
#endif
        }

        bool HasPerk(BGSPerk* a_perk) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_perk;
            return false;
#else
            using fn_t = bool(__thiscall*)(const Actor*, BGSPerk*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_HasPerk))(this, a_perk);
#endif
        }

        void VisitSpells(ForEachSpellVisitor* a_visitor) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*, ForEachSpellVisitor*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_VisitSpells))(this, a_visitor);
#else
            (void)a_visitor;
#endif
        }

        void VisitSpells(ForEachSpellVisitor& a_visitor) noexcept
        {
            VisitSpells(&a_visitor);
        }

        void Decapitate() noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_Decapitate))(this);
#endif
        }

        void KillImmediate() noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*, Actor*, float, bool, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_Kill))(this, nullptr, 0.0f, true, false);
#endif
        }

        std::int32_t RequestDetectionLevel(Actor* a_target, std::uint32_t a_flag = 3) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_target; (void)a_flag;
            return -1000;
#else
            using fn_t = std::int32_t(__thiscall*)(Actor*, Actor*, std::uint32_t);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_GetDetectionLevel))(this, a_target, a_flag);
#endif
        }

        bool IsGhost() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return false;
#else
            using fn_t = bool(__thiscall*)(const Actor*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_IsGhost))(this);
#endif
        }

        bool IsHostileToActor(Actor* a_other) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_other;
            return false;
#else
            using fn_t = bool(__thiscall*)(const Actor*, Actor*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_IsHostileToActor))(this, a_other);
#endif
        }

        bool IsInMidAir() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return false;
#else
            using fn_t = bool(__thiscall*)(const Actor*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_IsInMidAir))(this);
#endif
        }

        bool IsOverEncumbered() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return false;
#else
            using fn_t = bool(__thiscall*)(const Actor*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_IsOverencumbered))(this);
#endif
        }

        std::uint16_t GetLevel() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return 1;
#else
            using fn_t = std::uint16_t(__thiscall*)(const Actor*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_GetLevel))(this);
#endif
        }

        SOUL_LEVEL GetSoulSize() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return SOUL_LEVEL::kNone;
#else
            using fn_t = std::int32_t(__thiscall*)(const Actor*);
            return static_cast<SOUL_LEVEL>(reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_GetSoulSize))(this));
#endif
        }

        float GetActorValueModifier(ACTOR_VALUE_MODIFIER a_mod, ActorValue a_av) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_mod; (void)a_av;
            return 0.0f;
#else
            using fn_t = float(__thiscall*)(const Actor*, std::uint32_t, std::uint32_t);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_GetAVModifier))(this, static_cast<std::uint32_t>(a_mod), static_cast<std::uint32_t>(a_av));
#endif
        }

        float GetEquippedItemsWeight() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return 0.0f;
#else
            using fn_t = float(__thiscall*)(const Actor*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_GetEquippedWeight))(this);
#endif
        }

        void EvaluatePackage(bool a_immediate = false, bool a_resetAI = false) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*, bool, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_EvaluatePackage))(this, a_immediate, a_resetAI);
#else
            (void)a_immediate; (void)a_resetAI;
#endif
        }

        void ClearExtraArrows() noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_ClearExtraArrows))(this);
#endif
        }

        void QueueNiNodeUpdate(bool a_updateWeight = false) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_QueueNiNodeUpdate))(this, a_updateWeight);
#else
            (void)a_updateWeight;
#endif
        }

        void DoCombatSpellApply(SpellItem* a_spell, TESObjectREFR* a_target) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*, SpellItem*, TESObjectREFR*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_DoCombatSpellApply))(this, a_spell, a_target);
#else
            (void)a_spell; (void)a_target;
#endif
        }

        MagicSystem::WardState GetWardState() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return MagicSystem::WardState::kNone;
#else
            using fn_t = std::uint32_t(__thiscall*)(const Actor*);
            return static_cast<MagicSystem::WardState>(reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_GetWardState))(this));
#endif
        }

        bool TrapSoul(Actor* a_target) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_target;
            return false;
#else
            using fn_t = bool(__thiscall*)(Actor*, Actor*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_TrapSoul))(this, a_target);
#endif
        }

        void UpdateArmorAbility(TESForm* a_armor, ExtraDataList* a_extra = nullptr) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*, TESForm*, ExtraDataList*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_UpdateArmorAbility))(this, a_armor, a_extra);
#else
            (void)a_armor; (void)a_extra;
#endif
        }

        void UpdateWeaponAbility(TESForm* a_weapon, ExtraDataList* a_extra = nullptr, bool a_leftHand = false) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*, TESForm*, ExtraDataList*, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_UpdateWeaponAbility))(this, a_weapon, a_extra, a_leftHand);
#else
            (void)a_weapon; (void)a_extra; (void)a_leftHand;
#endif
        }

        void InterruptCast(bool a_refund) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(Actor*, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Actor_InterruptCast))(this, a_refund);
#else
            (void)a_refund;
#endif
        }

        void OnArmorActorValueChanged() noexcept
        {
            // LE recalculates armor rating dynamically on GetArmorValue / equipment update
        }
    };
    static_assert(offsetof(Actor, addedSpells) == 0xFC);
    static_assert(sizeof(Actor) == 0x19C);

    class Character : public Actor
    {
    public:
        static constexpr std::uintptr_t VTABLE_ADDR = LEAddr::Vtbl_Character;
    };
    static_assert(sizeof(Character) == 0x19C);

    struct MenuModeChangeEvent {};
    struct UserEventEnabledEvent {};
    struct BGSActorCellEvent {};
    struct BGSActorDeathEvent {};
    struct PositionPlayerEvent {};

    class PlayerCharacter : public Character,
                            public BSTEventSink<MenuOpenCloseEvent>,
                            public BSTEventSink<MenuModeChangeEvent>,
                            public BSTEventSink<UserEventEnabledEvent>,
                            public BSTEventSource<BGSActorCellEvent>,
                            public BSTEventSource<BGSActorDeathEvent>,
                            public BSTEventSource<PositionPlayerEvent>
    {
    public:
        static constexpr std::uintptr_t VTABLE_ADDR = LEAddr::Vtbl_PlayerCharacter;

        std::uint8_t              pad238[0x3CC - 0x238];
        BSTArray<ObjectRefHandle> currentMapMarkers;    // 3CC (approximate; verified below)
        std::uint8_t              pad3D8[0x42C - 0x3D8];
        TESFaction*               crimeFaction;         // 42C
        std::uint8_t              pad430[0x568 - 0x430];
        ObjectRefHandle           grabbedObject;        // 568
        std::uint8_t              pad56C[0x58C - 0x56C];
        NiNode*                   firstPersonSkeleton;  // 58C
        std::uint8_t              pad590[0x5AC - 0x590];
        ActorHandle               lastRiddenHorse;      // 5AC
        std::uint8_t              pad5B0[0x614 - 0x5B0];
        void*                     skills;               // 614
        ObjectRefHandle           targetHandle;         // 618
        std::uint8_t              pad61C[0x630 - 0x61C];
        BSTArray<ActorHandle>     hostileHandles;       // 630
        std::uint32_t             unk63C;               // 63C
        std::uint32_t             unk640;               // 640
        AlchemyItem*              pendingPoison;        // 644
        std::uint32_t             teammateCount;        // 648
        std::uint8_t              pad64C[0x6B0 - 0x64C];
        BGSLocation*              currentLocation;      // 6B0
        std::uint8_t              pad6B4[0x6E1 - 0x6B4];
        std::uint8_t              perkCount;            // 6E1
        std::uint16_t             unk6E2;               // 6E2
        std::uint32_t             unk6E4;               // 6E4
        BSTArray<void*>           tintMasks;            // 6E8
        BSTArray<void*>*          overlayTintMasks;     // 6F4
        std::uint8_t              pad6F8[0x72C - 0x6F8];

        static PlayerCharacter* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<PlayerCharacter**>(LEAddr::Reloc(LEAddr::g_thePlayer));
#endif
        }

        void SetPendingPoison(AlchemyItem* a_poison) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(PlayerCharacter*, AlchemyItem*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Player_SetPoison))(this, a_poison);
#else
            pendingPoison = a_poison;
#endif
        }

        void UpdateCrosshairs() noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(PlayerCharacter*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Player_OnCrosshairChanged))(this);
#endif
        }

        float GetArmorValue(InventoryEntryData* a_entry) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_entry;
            return 0.0f;
#else
            using fn_t = double(__thiscall*)(PlayerCharacter*, InventoryEntryData*);
            return static_cast<float>(reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Player_GetArmorValue))(this, a_entry));
#endif
        }

        float GetDamage(InventoryEntryData* a_entry) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_entry;
            return 0.0f;
#else
            using fn_t = double(__thiscall*)(PlayerCharacter*, InventoryEntryData*);
            return static_cast<float>(reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Player_GetDamage))(this, a_entry));
#endif
        }
    };
    static_assert(offsetof(PlayerCharacter, grabbedObject) == 0x568);
    static_assert(offsetof(PlayerCharacter, pendingPoison) == 0x644);
    static_assert(offsetof(PlayerCharacter, perkCount) == 0x6E1);
    static_assert(sizeof(PlayerCharacter) == 0x72C);

    // =========================================================================
    // Projectile (verified 32-bit LE ABI, size 0x140)
    // =========================================================================
    class Projectile : public TESObjectREFR
    {
    public:
        enum class Flags : std::uint32_t
        {
            kNone = 0,
            kAddedVisualEffectOnGround = 1u << 29
        };

        struct ProjectileRot
        {
            float x{ 0.0f };
            float z{ 0.0f };
        };

        struct LaunchData
        {
            virtual ~LaunchData() = default;
            LaunchData() noexcept = default;
            LaunchData(Actor* a_shooter, const NiPoint3& a_origin, const ProjectileRot& a_angles, TESAmmo* a_ammo, TESObjectWEAP* a_weapon) noexcept :
                origin(a_origin),
                projectileBase(a_ammo ? a_ammo->data.projectile : nullptr),
                shooter(a_shooter),
                weaponSource(a_weapon),
                ammoSource(a_ammo),
                angleZ(a_angles.z),
                angleX(a_angles.x),
                parentCell(a_shooter ? a_shooter->GetParentCell() : nullptr)
            {}

            NiPoint3        origin{};             // 04
            NiPoint3        contactNormal{};      // 10
            BGSProjectile*  projectileBase{ nullptr }; // 1C
            TESObjectREFR*  shooter{ nullptr };   // 20
            void*           combatController{ nullptr }; // 24
            TESObjectWEAP*  weaponSource{ nullptr }; // 28
            TESAmmo*        ammoSource{ nullptr };   // 2C
            float           angleZ{ 0.0f };       // 30
            float           angleX{ 0.0f };       // 34
            void*           unk38{ nullptr };     // 38
            TESObjectREFR*  desiredTarget{ nullptr }; // 3C
            float           unk40{ 0.0f };        // 40
            float           unk44{ 0.0f };        // 44
            TESObjectCELL*  parentCell{ nullptr };// 48
            MagicItem*      spell{ nullptr };     // 4C
            MagicSystem::CastingSource castingSource{ MagicSystem::CastingSource::kInstant }; // 50
            std::uint32_t   unk54{ 0 };           // 54
            EnchantmentItem* enchantItem{ nullptr }; // 58
            AlchemyItem*    poison{ nullptr };    // 5C
            std::int32_t    area{ 0 };            // 60
            float           power{ 1.0f };        // 64
            float           scale{ 1.0f };        // 68
            bool            alwaysHit{ false };   // 6C
            bool            noDamageOutsideCombat{ false }; // 6D
            bool            autoAim{ true };      // 6E
            bool            chainShatter{ false };// 6F
            bool            useOrigin{ true };    // 70
            bool            deferInitialization{ false }; // 71
            bool            forceConeOfFire{ false }; // 72
            std::uint8_t    pad73{ 0 };           // 73
        };

        std::uint8_t                     pad54[0xCC - 0x54];
        MagicItem*                       spell;        // CC
        MagicSystem::CastingSource       castingSource;// D0
        EffectSetting*                   avEffect;     // D4
        TESObjectWEAP*                   weaponSource; // D8
        TESAmmo*                         ammoSource;   // DC
        std::uint8_t                     padE0[0x134 - 0xE0];
        REX::EnumSet<Flags, std::uint32_t> flags;      // 134
        std::uint32_t                    unk138;       // 138
        std::uint32_t                    unk13C;       // 13C

        BGSProjectile* GetProjectileBase() const noexcept { return static_cast<BGSProjectile*>(baseForm); }

        static ProjectileHandle* Launch(ProjectileHandle* a_result, LaunchData& a_data) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_data;
            return a_result;
#else
            using fn_t = ProjectileHandle*(__cdecl*)(ProjectileHandle*, LaunchData&);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Projectile_Launch))(a_result, a_data);
#endif
        }

        static ProjectileHandle* LaunchSpell(ProjectileHandle* a_result, Actor* a_shooter, SpellItem* a_spell, const NiPoint3& a_origin, const ProjectileRot& a_angles) noexcept;
        static ProjectileHandle* LaunchSpell(ProjectileHandle* a_result, Actor* a_shooter, SpellItem* a_spell, MagicSystem::CastingSource a_source) noexcept;
    };
    static_assert(sizeof(Projectile) == 0x140);

    inline ObjectRefHandle::ObjectRefHandle(TESObjectREFR* a_refr) noexcept
    {
        if (!a_refr) {
            native_handle = 0;
            return;
        }
#ifdef PO3_PE_UNIT_TESTS
        native_handle = a_refr->formID;
#else
        using fn_t = void(__cdecl*)(RefHandle&, TESObjectREFR*);
        reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_CreateRefHandleByREFR))(native_handle, a_refr);
#endif
    }

    inline Actor* ActiveEffect::GetTargetActor() const noexcept
    {
        if (!target) {
            return nullptr;
        }
        auto* stats = target->GetTargetStatsObject();
        return (stats && stats->IsActor()) ? static_cast<Actor*>(stats) : nullptr;
    }

    template <> struct RTTITrait<TESObjectREFR>   { static constexpr std::uintptr_t value = LEAddr::RTTI_TESObjectREFR; };
    template <> struct RTTITrait<Actor>           { static constexpr std::uintptr_t value = LEAddr::RTTI_Actor; };
    template <> struct RTTITrait<Character>       { static constexpr std::uintptr_t value = LEAddr::RTTI_Character; };
    template <> struct RTTITrait<PlayerCharacter> { static constexpr std::uintptr_t value = LEAddr::RTTI_PlayerCharacter; };
    template <> struct RTTITrait<Projectile>      { static constexpr std::uintptr_t value = LEAddr::RTTI_Projectile; };
}
