#pragma once

#include "LE/RE/Forms.h"

namespace RE
{
    class EffectSetting;
    class MagicItem;
    class MagicTarget;
    class ActiveEffect;

    // =========================================================================
    // EffectSetting (verified 32-bit LE ABI, size 0xF4)
    // =========================================================================
    class EffectSetting : public TESForm,
                          public TESFullName,
                          public BGSMenuDisplayObject,
                          public BGSKeywordForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::MagicEffect;

        enum class Archetype : std::uint32_t
        {
            kValueModifier = 0,
            kScript = 1,
            kDispel = 2,
            kCureDisease = 3,
            kAbsorb = 4,
            kDualValueModifier = 5,
            kCalm = 6,
            kDemoralize = 7,
            kFrenzy = 8,
            kDisarm = 9,
            kCommandSummoned = 10,
            kInvisibility = 11,
            kLight = 12,
            kDarkness = 13,
            kNightEye = 14,
            kLock = 15,
            kOpen = 16,
            kBoundWeapon = 17,
            kSummonCreature = 18,
            kDetectLife = 19,
            kTelekinesis = 20,
            kParalysis = 21,
            kReanimate = 22,
            kSoulTrap = 23,
            kTurnUndead = 24,
            kGuide = 25,
            kWerewolfFeed = 26,
            kCureParalysis = 27,
            kCureAddiction = 28,
            kCurePoison = 29,
            kConcussion = 30,
            kValueAndParts = 31,
            kAccumulateMagnitude = 32,
            kStagger = 33,
            kPeakValueModifier = 34,
            kCloak = 35,
            kWerewolf = 36,
            kSlowTime = 37,
            kRally = 38,
            kEnhanceWeapon = 39,
            kSpawnHazard = 40,
            kEtherealize = 41,
            kBanish = 42,
            kSpawnScriptedRef = 43,
            kDisguise = 44,
            kGrabActor = 45,
            kVampireLord = 46
        };

        struct EffectSettingData
        {
            enum class Flag : std::uint32_t
            {
                kNone = 0,
                kHostile = 1u << 0,
                kRecover = 1u << 1,
                kDetrimental = 1u << 2,
                kSnapToNavMesh = 1u << 3,
                kNoHitEvent = 1u << 4,
                kDispelWithKeywords = 1u << 8,
                kNoDuration = 1u << 9,
                kNoMagnitude = 1u << 10,
                kNoArea = 1u << 11,
                kFXPersist = 1u << 12,
                kGoryVisuals = 1u << 14,
                kHideInUI = 1u << 15,
                kNoRecast = 1u << 17,
                kPowerAffectsMagnitude = 1u << 21,
                kPowerAffectsDuration = 1u << 22,
                kPainless = 1u << 26,
                kNoHitEffect = 1u << 27,
                kNoDeathDispel = 1u << 28
            };

            REX::EnumSet<Flag, std::uint32_t> flags;              // 00 (38)
            float                             baseCost;           // 04 (3C)
            TESForm*                          associatedForm;     // 08 (40)
            ActorValue                        associatedSkill;    // 0C (44)
            ActorValue                        resistVariable;     // 10 (48)
            std::int16_t                      numCounterEffects;  // 14 (4C)
            std::uint16_t                     pad16;              // 16 (4E)
            TESObjectLIGH*                    light;              // 18 (50)
            float                             taperWeight;        // 1C (54)
            TESEffectShader*                  effectShader;       // 20 (58)
            TESEffectShader*                  enchantShader;      // 24 (5C)
            std::int32_t                      minimumSkill;       // 28 (60)
            std::int32_t                      spellmakingArea;    // 2C (64)
            float                             spellmakingChargeTime; // 30 (68)
            float                             taperCurve;         // 34 (6C)
            float                             taperDuration;      // 38 (70)
            float                             secondAVWeight;     // 3C (74)
            Archetype                         archetype;          // 40 (78)
            ActorValue                        primaryAV;          // 44 (7C)
            BGSProjectile*                    projectileBase;     // 48 (80)
            BGSExplosion*                     explosion;          // 4C (84)
            MagicSystem::CastingType          castingType;        // 50 (88)
            MagicSystem::Delivery             delivery;           // 54 (8C)
            ActorValue                        secondaryAV;        // 58 (90)
            BGSArtObject*                     castingArt;         // 5C (94)
            BGSArtObject*                     hitEffectArt;       // 60 (98)
            BGSImpactDataSet*                 impactDataSet;      // 64 (9C)
            float                             skillUsageMult;     // 68 (A0)
            BGSDualCastData*                  dualCastData;       // 6C (A4)
            float                             dualCastScale;      // 70 (A8)
            BGSArtObject*                     enchantEffectArt;   // 74 (AC)
            void*                             hitVisuals;         // 78 (B0)
            void*                             enchantVisuals;     // 7C (B4)
            SpellItem*                        equipAbility;       // 80 (B8)
            TESImageSpaceModifier*            imageSpaceMod;      // 84 (BC)
            BGSPerk*                          perk;               // 88 (C0)
            std::uint32_t                     castingSoundLevel;  // 8C (C4)
            float                             aiScore;            // 90 (C8)
            float                             aiDelayTimer;       // 94 (CC)
        };
        static_assert(sizeof(EffectSettingData) == 0x98);

        struct SoundPair
        {
            MagicSystem::SoundID    id;    // 00
            BGSSoundDescriptorForm* sound; // 04
        };

        std::uint32_t                unk30;          // 30
        std::uint32_t                unk34;          // 34
        EffectSettingData            data;           // 38
        BSSimpleList<EffectSetting*> counterEffects; // D0
        BSTArray<SoundPair>          effectSounds;   // D8
        BSFixedString                magicItemDescription; // E4
        std::int32_t                 effectLoadedCount; // E8
        std::int32_t                 associatedItemLoadedCount; // EC
        TESCondition                 conditions;     // F0

        Archetype  GetArchetype() const noexcept { return data.archetype; }
        ActorValue GetMagickSkill() const noexcept { return data.associatedSkill; }
        bool       IsHostile() const noexcept { return data.flags.any(EffectSettingData::Flag::kHostile); }
        bool       IsDetrimental() const noexcept { return data.flags.any(EffectSettingData::Flag::kDetrimental); }
        bool       HasArchetype(Archetype a_type) const noexcept { return data.archetype == a_type; }
    };
    static_assert(sizeof(EffectSetting) == 0xF4);

    using EffectArchetype = EffectSetting::Archetype;

    // =========================================================================
    // Effect / EffectItem (verified 32-bit LE ABI, size 0x18)
    // =========================================================================
    struct Effect
    {
        struct EffectItemData
        {
            float         magnitude; // 00
            std::uint32_t area;      // 04
            std::uint32_t duration;  // 08
        };
        static_assert(sizeof(EffectItemData) == 0x0C);

        EffectItemData effectItem; // 00
        EffectSetting* baseEffect; // 0C
        float          cost;       // 10
        TESCondition   conditions; // 14

        float         GetMagnitude() const noexcept { return effectItem.magnitude; }
        std::uint32_t GetArea() const noexcept { return effectItem.area; }
        std::uint32_t GetDuration() const noexcept { return effectItem.duration; }
        bool          IsHostile() const noexcept { return baseEffect && baseEffect->IsHostile(); }
        void          Copy(const Effect* a_src) noexcept
        {
            if (a_src) {
                effectItem = a_src->effectItem;
                baseEffect = a_src->baseEffect;
                cost = a_src->cost;
                conditions.head = nullptr;
            }
        }
    };
    static_assert(sizeof(Effect) == 0x18);

    // =========================================================================
    // MagicItem & Subclasses (verified 32-bit LE ABI)
    // =========================================================================
    class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
    {
    public:
        virtual MagicSystem::SpellType   GetSpellType() const = 0;                 // 54
        virtual void                     SetCastingType(MagicSystem::CastingType) {} // 55
        virtual MagicSystem::CastingType GetCastingType() const = 0;               // 56
        virtual void                     SetDelivery(MagicSystem::Delivery) {}     // 57
        virtual MagicSystem::Delivery    GetDelivery() const = 0;                  // 58
        virtual bool                     IsValidDelivery(MagicSystem::Delivery) { return true; } // 59
        virtual float                    GetFixedCastDuration() const { return 0.0f; } // 5A
        virtual float                    GetRange() const { return 0.0f; }         // 5B
        virtual bool                     IgnoresResistance() const { return false; } // 5C
        virtual bool                     IgnoreLOS() const { return false; }       // 5D
        virtual bool                     IsFood() const { return false; }          // 5E
        virtual bool                     GetNoAbsorb() const { return false; }     // 5F
        virtual bool                     GetNoDualCastModifications() const { return false; } // 60
        virtual bool                     GetSkillUsageData(void*) const { return false; } // 61
        virtual bool                     IsPoison() const { return GetSpellType() == MagicSystem::SpellType::kPoison; } // 62
        virtual bool                     IsMedicine() const { return false; }      // 63
        virtual void                     AdjustCost(float&, Actor*) const {}       // 64
        virtual float                    GetChargeTime() const { return 0.0f; }    // 65
        virtual std::uint32_t            GetMaxEffectCount() const { return 0; }   // 66
        virtual ActorValue               GetAssociatedSkill() const { return ActorValue::kNone; } // 67
        virtual bool                     IsTwoHanded() const { return false; }     // 68
        virtual std::uint32_t            GetChunkID() = 0;                         // 69
        virtual void                     CopyMagicItemData(MagicItem*) = 0;        // 6A
        virtual void                     LoadMagicItemChunk(TESFile*, std::uint32_t) {} // 6B
        virtual void                     LoadChunkDataPostProcess(TESFile*) {}     // 6C
        virtual void*                    GetData1() = 0;                           // 6D
        virtual const void*              GetData2() const = 0;                     // 6E
        virtual std::uint32_t            GetDataSize() const = 0;                  // 6F
        virtual void                     InitFromChunk(TESFile*) = 0;              // 70

        BSTArray<Effect*> effects;        // 34
        std::int32_t      hostileCount;   // 40
        EffectSetting*    avEffectSetting;// 44
        std::uint32_t     preloadCount;   // 48
        void*             preloadedItem;  // 4C

        float CalculateMagickaCost(Actor* a_caster) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_caster;
            return 0.0f;
#else
            using fn_t = double(__thiscall*)(const MagicItem*, Actor*);
            return static_cast<float>(reinterpret_cast<fn_t>(LEAddr::Reloc(0x00406EF0))(this, a_caster));
#endif
        }

        Effect* GetCostliestEffectItem(std::int32_t a_arg1 = 5, bool a_arg2 = false) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_arg1; (void)a_arg2;
            return effects.empty() ? nullptr : effects[0];
#else
            using fn_t = Effect*(__thiscall*)(const MagicItem*, int, bool);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(0x00407860))(this, a_arg1, a_arg2);
#endif
        }

        bool IsHostile() const noexcept { return hostileCount > 0; }
    };
    static_assert(sizeof(MagicItem) == 0x50);

    class SpellItem : public MagicItem,
                      public BGSEquipType,
                      public BGSMenuDisplayObject,
                      public TESDescription
    {
    public:
        static constexpr auto FORMTYPE = FormType::Spell;
        enum class SpellFlag : std::uint32_t
        {
            kNone = 0,
            kCostOverride = 1u << 0,
            kFoodItem = 1u << 1,
            kExtendDuration = 1u << 3,
            kPCStartSpell = 1u << 17,
            kInstantCast = 1u << 18,
            kIgnoreLOSCheck = 1u << 19,
            kIgnoreResistance = 1u << 20,
            kNoAbsorb = 1u << 21,
            kNoDualCastMods = 1u << 23
        };
        struct Data
        {
            std::int32_t                         costOverride; // 00 (6C)
            REX::EnumSet<SpellFlag, std::uint32_t> flags;      // 04 (70)
            MagicSystem::SpellType               spellType;    // 08 (74)
            float                                chargeTime;   // 0C (78)
            MagicSystem::CastingType             castingType;  // 10 (7C)
            MagicSystem::Delivery                delivery;     // 14 (80)
            float                                castDuration; // 18 (84)
            float                                range;        // 1C (88)
            BGSPerk*                             castingPerk;  // 20 (8C)
        } data; // 6C
    };
    static_assert(sizeof(SpellItem) == 0x90);

    class ScrollItem : public SpellItem,
                       public TESModelTextureSwap,
                       public BGSDestructibleObjectForm,
                       public BGSPickupPutdownSounds,
                       public TESWeightForm,
                       public TESValueForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Scroll;
    };
    static_assert(sizeof(ScrollItem) == 0xD0);

    class EnchantmentItem : public MagicItem
    {
    public:
        static constexpr auto FORMTYPE = FormType::Enchantment;
        enum class EnchantmentFlag : std::uint32_t
        {
            kNone = 0,
            kCostOverride = 1 << 0,
            kFoodItem = 1 << 1,
            kExtendDuration = 1 << 3
        };
        struct Data
        {
            std::int32_t                               costOverride;    // 00 (50)
            REX::EnumSet<EnchantmentFlag, std::uint32_t> flags;         // 04 (54)
            MagicSystem::CastingType                   castingType;     // 08 (58)
            std::int32_t                               chargeOverride;  // 0C (5C)
            MagicSystem::Delivery                      delivery;        // 10 (60)
            MagicSystem::SpellType                     spellType;       // 14 (64)
            float                                      chargeTime;      // 18 (68)
            EnchantmentItem*                           baseEnchantment; // 1C (6C)
            BGSListForm*                               wornRestrictions;// 20 (70)
        } data; // 50
    };
    static_assert(sizeof(EnchantmentItem) == 0x74);

    class AlchemyItem : public MagicItem,
                        public TESModelTextureSwap,
                        public TESIcon,
                        public BGSMessageIcon,
                        public TESWeightForm,
                        public BGSEquipType,
                        public BGSDestructibleObjectForm,
                        public BGSPickupPutdownSounds
    {
    public:
        static constexpr auto FORMTYPE = FormType::AlchemyItem;
        enum class AlchemyFlag : std::uint32_t
        {
            kNone = 0,
            kCostOverride = 1 << 0,
            kFoodItem = 1 << 1,
            kExtendDuration = 1 << 3,
            kMedicine = 1 << 16,
            kPoison = 1 << 17
        };
        struct Data
        {
            std::int32_t                             costOverride;    // 00
            REX::EnumSet<AlchemyFlag, std::uint32_t> flags;           // 04
            SpellItem*                               addictionItem;   // 08
            float                                    addictionChance; // 0C
            BGSSoundDescriptorForm*                  consumptionSound;// 10
        } data;            // A4
        TESIcon messageIcon; // B8

        bool IsFood() const noexcept { return data.flags.any(AlchemyFlag::kFoodItem); }
        bool IsPoison() const noexcept { return data.flags.any(AlchemyFlag::kPoison); }
        bool IsMedicine() const noexcept { return data.flags.any(AlchemyFlag::kMedicine); }
    };
    static_assert(sizeof(AlchemyItem) == 0xC0);

    class IngredientItem : public MagicItem,
                           public TESModelTextureSwap,
                           public TESIcon,
                           public TESWeightForm,
                           public BGSEquipType,
                           public BGSDestructibleObjectForm,
                           public BGSPickupPutdownSounds,
                           public TESValueForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Ingredient;
    };

    // =========================================================================
    // ActiveEffect, CommandEffect, ReanimateEffect, MagicTarget (32-bit LE ABI)
    // =========================================================================
    class MagicTarget
    {
    public:
        struct AddTargetData
        {
            TESObjectREFR*           caster;                // 00
            MagicItem*               magicItem;             // 04
            Effect*                  effect;                // 08
            TESBoundObject*          source;                // 0C
            void*                    explosion;             // 10
            NiPoint3                 explosionPoint;        // 14
            float                    magnitude;             // 20
            float                    unk24;                 // 24
            MagicSystem::CastingSource castingSource;       // 28
            std::uint8_t             unk2C;                 // 2C
            bool                     dualCasted;            // 2D
            std::uint16_t            pad2E;                 // 2E
        };

        class ForEachActiveEffectVisitor
        {
        public:
            virtual ~ForEachActiveEffectVisitor() = default;
            virtual BSContainer::ForEachResult Accept(ActiveEffect* a_effect) = 0;
        };

        virtual ~MagicTarget() = default;                                       // 00
        virtual bool                         AddTarget(AddTargetData&) { return false; } // 01
        virtual TESObjectREFR*               GetTargetStatsObject() { return nullptr; }  // 02
        virtual bool                         MagicTargetIsActor() const { return false; }// 03
        virtual bool                         IsInvulnerable() { return false; }          // 04
        virtual void                         InvalidateCommandedActorEffect(ActiveEffect*) {} // 05
        virtual bool                         CanAddActiveEffect() = 0;                   // 06
        virtual BSSimpleList<ActiveEffect*>* GetActiveEffectList() = 0;                  // 07
        virtual void                         EffectAdded(ActiveEffect*) {}               // 08
        virtual void                         EffectRemoved(ActiveEffect*) {}             // 09
        virtual float                        CheckResistance(MagicItem*, Effect*, TESBoundObject*) { return 1.0f; } // 0A
        virtual bool                         CheckAbsorb(Actor*, MagicItem*, const Effect*) { return false; }       // 0B

        void* postUpdateDispelList; // 04
        std::uint8_t flags;         // 08
        std::uint8_t pad09[3];      // 09

        bool HasMagicEffect(EffectSetting* a_effect) const noexcept;
        bool HasEffectWithArchetype(EffectSetting::Archetype a_type) const noexcept;
    };
    static_assert(sizeof(MagicTarget) == 0x0C);

    class ActiveEffect
    {
    public:
        static constexpr VMTypeID VMTYPEID = 139; // Verified TESV 1.9.32 kFormType_ActiveMagicEffect = 0x8B

        enum class Flag : std::uint32_t
        {
            kNone = 0,
            kHasConditions = 1 << 7,
            kRecovers = 1 << 9,
            kInactive = 1 << 15,
            kDispelled = 1 << 18
        };

        virtual ~ActiveEffect() = default;                 // 00
        virtual void AdjustForPerks(Actor*, MagicTarget*) {} // 01
        virtual void OnAdd(MagicTarget*) {}                // 02
        virtual void OnRemove() {}                         // 03
        virtual TESObjectREFR* GetVisualsTarget() { return nullptr; } // 04
        virtual void Update(float) {}                      // 05
        virtual void EvaluateConditions(float, bool) {}    // 06
        virtual bool IsCausingHealthDamage() { return false; } // 07
        virtual void SetLocation(const NiPoint3&) {}       // 08
        virtual void SaveGame(void*) {}                    // 09
        virtual void LoadGame(void*) {}                    // 0A
        virtual void FinishLoadGame(void*) {}              // 0B
        virtual void Revert(void*) {}                      // 0C
        virtual std::int32_t Compare(ActiveEffect*) { return 0; } // 0D
        virtual void HandleEvent(const BSFixedString&) {}  // 0E
        virtual void SwitchAttachedRoot(NiNode*, NiNode*) {} // 0F
        virtual void HandleQueuedStart() {}                // 10
        virtual bool ShouldDispelOnDeath() const { return true; } // 11
        virtual bool GetAllowMultiple() const { return true; } // 12
        virtual void ClearTargetImpl() {}                  // 13
        virtual void Start() {}                            // 14
        virtual void Finish() {}                           // 15
        virtual bool CanFinish() { return true; }          // 16
        virtual bool CheckCustomSkillUseConditions() const { return true; } // 17
        virtual float GetCustomSkillUseMagnitudeMultiplier(float) const { return 1.0f; } // 18

        std::uint8_t                     controller[0x18]; // 04
        std::int32_t                     unk1C;            // 1C
        std::uint32_t                    unk20;            // 20
        std::uint32_t                    unk24;            // 24
        ActorHandle                      caster;           // 28
        NiNode*                          sourceNode;       // 2C
        MagicItem*                       spell;            // 30
        Effect*                          effect;           // 34
        MagicTarget*                     target;           // 38
        TESBoundObject*                  source;           // 3C
        BSSimpleList<void*>*             hitEffects;       // 40
        MagicItem*                       displacementSpell;// 44
        float                            elapsedSeconds;   // 48
        float                            duration;         // 4C
        float                            magnitude;        // 50
        REX::EnumSet<Flag, std::uint32_t> flags;           // 54
        std::uint32_t                    conditionStatus;  // 58
        std::uint16_t                    usUniqueID;       // 5C
        std::uint16_t                    pad5E;            // 5E
        MagicSystem::CastingSource       castingSource;    // 60

        EffectSetting* GetBaseObject() const noexcept { return effect ? effect->baseEffect : nullptr; }
        ActorPtr       GetCasterActor() const noexcept { return caster.get(); }
        Actor*         GetTargetActor() const noexcept;
        void           Dispel(bool a_force) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(ActiveEffect*, bool);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_ActiveEffect_Dispel))(this, a_force);
#else
            (void)a_force;
#endif
        }
    };
    static_assert(sizeof(ActiveEffect) == 0x64);

    class CommandEffect : public ActiveEffect
    {
    public:
        ActorHandle commandedActor; // 64
    };
    static_assert(offsetof(CommandEffect, commandedActor) == 0x64);

    class ReanimateEffect : public CommandEffect
    {
    public:
        static constexpr std::uintptr_t VTABLE_ADDR = LEAddr::Vtbl_ReanimateEffect;
        bool          unk68;    // 68
        std::uint8_t  pad69[3]; // 69
    };

    class MagicFavorites
    {
    public:
        virtual ~MagicFavorites() = default;
        std::uint32_t      pad04;   // 04
        BSTArray<TESForm*> spells;  // 08
        BSTArray<TESForm*> hotkeys; // 14

        static MagicFavorites* GetSingleton() noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return nullptr;
#else
            return *reinterpret_cast<MagicFavorites**>(LEAddr::Reloc(LEAddr::g_magicFavorites));
#endif
        }

        void SetFavorite(TESForm* a_form) noexcept
        {
            if (!a_form) {
                return;
            }
            for (auto* f : spells) {
                if (f == a_form) {
                    return;
                }
            }
            spells.push_back(a_form);
        }

        void RemoveFavorite(TESForm* a_form) noexcept
        {
            if (!a_form) {
                return;
            }
            for (std::uint32_t i = 0; i < spells.size(); ++i) {
                if (spells[i] == a_form) {
                    for (std::uint32_t j = i; j + 1 < spells.size(); ++j) {
                        spells[j] = spells[j + 1];
                    }
                    spells._size--;
                    break;
                }
            }
            for (auto*& hk : hotkeys) {
                if (hk == a_form) {
                    hk = nullptr;
                }
            }
        }
    };
    static_assert(sizeof(MagicFavorites) == 0x20);

    inline bool MagicTarget::HasMagicEffect(EffectSetting* a_effect) const noexcept
    {
        auto* list = const_cast<MagicTarget*>(this)->GetActiveEffectList();
        if (!list || !a_effect) {
            return false;
        }
        for (auto* ae : *list) {
            if (ae && ae->GetBaseObject() == a_effect) {
                return true;
            }
        }
        return false;
    }

    inline bool MagicTarget::HasEffectWithArchetype(EffectSetting::Archetype a_type) const noexcept
    {
        auto* list = const_cast<MagicTarget*>(this)->GetActiveEffectList();
        if (!list) {
            return false;
        }
        for (auto* ae : *list) {
            if (ae) {
                if (auto* base = ae->GetBaseObject(); base && base->HasArchetype(a_type)) {
                    return true;
                }
            }
        }
        return false;
    }

    template <> struct RTTITrait<EffectSetting>   { static constexpr std::uintptr_t value = LEAddr::RTTI_EffectSetting; };
    template <> struct RTTITrait<MagicItem>       { static constexpr std::uintptr_t value = LEAddr::RTTI_MagicItem; };
    template <> struct RTTITrait<SpellItem>       { static constexpr std::uintptr_t value = LEAddr::RTTI_SpellItem; };
    template <> struct RTTITrait<ScrollItem>      { static constexpr std::uintptr_t value = LEAddr::RTTI_ScrollItem; };
    template <> struct RTTITrait<EnchantmentItem> { static constexpr std::uintptr_t value = LEAddr::RTTI_EnchantmentItem; };
    template <> struct RTTITrait<AlchemyItem>     { static constexpr std::uintptr_t value = LEAddr::RTTI_AlchemyItem; };
    template <> struct RTTITrait<IngredientItem>  { static constexpr std::uintptr_t value = LEAddr::RTTI_IngredientItem; };
}
