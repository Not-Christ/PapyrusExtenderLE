#pragma once

#include "LE/RE/Core.h"
#include "LE/RE/Condition.h"
#include "LE/RE/Events.h"

namespace RE
{
    class TESFile;
    class TESForm;
    class TESObjectREFR;
    class Actor;
    class TESObjectARMO;
    class TESObjectARMA;
    class TESObjectSTAT;
    class TESObjectWEAP;
    class TESObjectBOOK;
    class TESObjectLIGH;
    class TESRace;
    class TESFaction;
    class TESClass;
    class TESCombatStyle;
    class TESGlobal;
    class TESQuest;
    class TESPackage;
    class TESTopic;
    class TESTopicInfo;
    class TESIdleForm;
    class TESShout;
    class TESWordOfPower;
    class TESWeather;
    class TESImageSpace;
    class TESImageSpaceModifier;
    class TESEffectShader;
    class TESNPC;
    class SpellItem;
    class EnchantmentItem;
    class AlchemyItem;
    class ScrollItem;
    class EffectSetting;
    class BGSKeyword;
    class BGSListForm;
    class BGSLocation;
    class BGSPerk;
    class BGSProjectile;
    class BGSExplosion;
    class BGSArtObject;
    class BGSImpactDataSet;
    class BGSDualCastData;
    class BGSSoundDescriptorForm;
    class BGSEquipSlot;
    class BGSColorForm;
    class BGSTextureSet;
    class BGSHeadPart;
    class BGSOutfit;
    class BGSVoiceType;
    class BGSBodyPartData;
    class BGSMaterialType;
    class BGSFootstepSet;
    class BGSReferenceEffect;
    class BGSLightingTemplate;
    class BGSScene;
    class BGSBaseAlias;
    class BGSRefAlias;
    class BGSLocAlias;
    class BGSAssociationType;
    class BGSCameraPath;
    class BGSConstructibleObject;
    class BGSDebris;
    class BGSHazard;
    class BGSMaterialObject;
    class BGSMessage;
    class BGSRelationship;
    class BGSShaderParticleGeometryData;
    class NiAVObject;
    class NiNode;
    class BSFaceGenNiNode;
    struct MenuOpenCloseEvent;

    // =========================================================================
    // BaseFormComponent & Form Components (verified 32-bit LE ABI)
    // =========================================================================
    class BaseFormComponent
    {
    public:
        virtual ~BaseFormComponent() = default;
        virtual void InitializeDataComponent() {}
        virtual void ClearDataComponent() {}
        virtual void CopyComponent(BaseFormComponent*) {}
    };
    static_assert(sizeof(BaseFormComponent) == 0x04);

    class TESFullName : public BaseFormComponent
    {
    public:
        BSFixedString fullName; // 04

        const char* GetFullName() const noexcept { return fullName.c_str(); }
        std::uint32_t GetFullNameLength() const noexcept { return fullName.size(); }
    };
    static_assert(sizeof(TESFullName) == 0x08);

    class TESTexture : public BaseFormComponent
    {
    public:
        virtual std::uint32_t GetMaxAllowedSize() { return 0; }
        virtual const char*   GetAsNormalFile(BSString&) const { return nullptr; }
        virtual const char*   GetDefaultPath() const { return "Textures\\"; }

        BSFixedString textureName; // 04
    };
    static_assert(sizeof(TESTexture) == 0x08);

    class TESTexture1024 : public TESTexture {};
    static_assert(sizeof(TESTexture1024) == 0x08);

    class TESIcon : public TESTexture {};
    static_assert(sizeof(TESIcon) == 0x08);

    class BGSMessageIcon : public BaseFormComponent
    {
    public:
        TESIcon icon; // 04
    };
    static_assert(sizeof(BGSMessageIcon) == 0x0C);

    class TESModel : public BaseFormComponent
    {
    public:
        virtual const char* GetModel() const { return model.c_str(); }
        virtual void        SetModel(const char* a_model) { model = a_model; }
        virtual void*       GetAsModelTextureSwap() { return nullptr; }

        BSFixedString  model;          // 04
        std::uint32_t* textures;       // 08
        std::uint32_t* addons;         // 0C
        std::uint16_t  numTextures;    // 10
        std::uint16_t  numAddons;      // 12
    };
    static_assert(sizeof(TESModel) == 0x14);

    class TESModelTri : public TESModel {};
    class TESModelRDT : public TESModel {};
    class BGSTextureModel : public TESModel {};
    class BGSBehaviorGraphModel : public TESModel {};

    class TESModelTextureSwap : public TESModel
    {
    public:
        struct AlternateTexture
        {
            BGSTextureSet* txSet;   // 00
            std::uint32_t  index3D; // 04
            BSFixedString  name3D;  // 08
        };
        static_assert(sizeof(AlternateTexture) == 0x0C);

        AlternateTexture* alternateTextures;    // 14
        std::uint32_t     numAlternateTextures; // 18
    };
    static_assert(sizeof(TESModelTextureSwap) == 0x1C);

    class TESValueForm : public BaseFormComponent
    {
    public:
        std::int32_t value; // 04
    };
    static_assert(sizeof(TESValueForm) == 0x08);

    class TESWeightForm : public BaseFormComponent
    {
    public:
        float weight; // 04
    };
    static_assert(sizeof(TESWeightForm) == 0x08);

    class TESAttackDamageForm : public BaseFormComponent
    {
    public:
        virtual std::uint16_t GetAttackDamage() const { return attackDamage; }

        std::uint16_t attackDamage; // 04
        std::uint16_t pad06;        // 06
    };
    static_assert(sizeof(TESAttackDamageForm) == 0x08);

    class BGSEquipType : public BaseFormComponent
    {
    public:
        virtual BGSEquipSlot* GetEquipSlot() const { return equipSlot; }
        virtual void          SetEquipSlot(BGSEquipSlot* a_slot) { equipSlot = a_slot; }

        BGSEquipSlot* equipSlot; // 04
    };
    static_assert(sizeof(BGSEquipType) == 0x08);

    class BGSMenuDisplayObject : public BaseFormComponent
    {
    public:
        virtual TESForm* GetMenuDisplayObject() const { return menuDispObject; }

        TESForm* menuDispObject; // 04
    };
    static_assert(sizeof(BGSMenuDisplayObject) == 0x08);

    class BGSPreloadable : public BaseFormComponent
    {
    public:
        virtual void Unk_04() {}
    };
    static_assert(sizeof(BGSPreloadable) == 0x04);

    class BGSDestructibleObjectForm : public BaseFormComponent
    {
    public:
        void* data; // 04
    };
    static_assert(sizeof(BGSDestructibleObjectForm) == 0x08);

    class BGSPickupPutdownSounds : public BaseFormComponent
    {
    public:
        BGSSoundDescriptorForm* pickupSound;  // 04
        BGSSoundDescriptorForm* putdownSound; // 08
    };
    static_assert(sizeof(BGSPickupPutdownSounds) == 0x0C);

    class BGSBlockBashData : public BaseFormComponent
    {
    public:
        BGSImpactDataSet* blockBashImpactDataSet; // 04
        BGSMaterialType*  alternateBlockMaterial; // 08
    };
    static_assert(sizeof(BGSBlockBashData) == 0x0C);

    class BGSOpenCloseForm
    {
    public:
        virtual ~BGSOpenCloseForm() = default;
        virtual void HandleOpen(TESObjectREFR*, TESObjectREFR*) {}
        virtual void HandleClose(TESObjectREFR*, TESObjectREFR*) {}
        virtual bool CanProcessOpenClose() { return false; }
    };
    static_assert(sizeof(BGSOpenCloseForm) == 0x04);

    class TESMagicTargetForm
    {
    public:
        // Empty marker base in LE (0 bytes via EBO or non-virtual)
    };

    class TESDescription : public BaseFormComponent
    {
    public:
        std::uint32_t fileOffset;       // 04
        std::uint32_t chunkOffset;      // 08 (BGSLocalizedStringDL = 4 bytes)

        void GetDescription(BSString& a_out, TESForm* a_parent, std::uint32_t a_fieldType = 'DESC') noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(TESDescription*, BSString*, TESForm*, std::uint32_t);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESDescription_Get))(this, &a_out, a_parent, a_fieldType);
#else
            (void)a_out; (void)a_parent; (void)a_fieldType;
#endif
        }
    };
    static_assert(sizeof(TESDescription) == 0x0C);

    class BGSKeywordForm : public BaseFormComponent
    {
    public:
        virtual bool         HasKeyword(const BGSKeyword* a_keyword) const;
        virtual BGSKeyword*  GetDefaultKeyword() const { return nullptr; }

        BGSKeyword**  keywords;    // 04
        std::uint32_t numKeywords; // 08

        bool HasKeywordID(FormID a_formID) const noexcept;
        bool HasKeywordString(std::string_view a_editorID) const noexcept;
        bool AddKeyword(BGSKeyword* a_keyword) noexcept;
        bool RemoveKeyword(BGSKeyword* a_keyword) noexcept;
        bool RemoveKeyword(std::uint32_t a_index) noexcept;

        std::uint32_t GetNumKeywords() const noexcept { return numKeywords; }
        std::optional<BGSKeyword*> GetKeywordAt(std::uint32_t a_idx) const noexcept
        {
            if (keywords && a_idx < numKeywords) {
                return keywords[a_idx];
            }
            return std::nullopt;
        }
        std::optional<std::uint32_t> GetKeywordIndex(BGSKeyword* a_keyword) const noexcept
        {
            if (!keywords || !a_keyword) {
                return std::nullopt;
            }
            for (std::uint32_t i = 0; i < numKeywords; ++i) {
                if (keywords[i] == a_keyword) {
                    return i;
                }
            }
            return std::nullopt;
        }
    };
    static_assert(sizeof(BGSKeywordForm) == 0x0C);

    class TESEnchantableForm : public BaseFormComponent
    {
    public:
        virtual std::uint16_t GetCastingType() const { return castingType; }

        EnchantmentItem* formEnchanting;       // 04
        std::uint16_t    castingType;          // 08
        std::uint16_t    amountofEnchantment;  // 0A
    };
    static_assert(sizeof(TESEnchantableForm) == 0x0C);

    class BGSBipedObjectForm : public BaseFormComponent
    {
    public:
        using BipedObjectSlot = BIPED_MODEL::BipedObjectSlot;
        enum class ArmorType : std::uint32_t
        {
            kLightArmor = 0,
            kHeavyArmor = 1,
            kClothing = 2
        };

        struct Data
        {
            REX::EnumSet<BipedObjectSlot, std::uint32_t> bipedObjectSlots; // 00
            ArmorType                                    armorType;        // 04
        } bipedModelData; // 04

        BipedObjectSlot GetSlotMask() const noexcept { return bipedModelData.bipedObjectSlots.get(); }
        void            SetSlotMask(BipedObjectSlot a_mask) noexcept { bipedModelData.bipedObjectSlots = a_mask; }
        bool            HasPartOf(BipedObjectSlot a_flag) const noexcept { return bipedModelData.bipedObjectSlots.any(a_flag); }
        ArmorType       GetArmorType() const noexcept { return bipedModelData.armorType; }
        bool            IsLightArmor() const noexcept { return bipedModelData.armorType == ArmorType::kLightArmor; }
        bool            IsHeavyArmor() const noexcept { return bipedModelData.armorType == ArmorType::kHeavyArmor; }
        bool            IsClothing() const noexcept { return bipedModelData.armorType == ArmorType::kClothing; }
    };
    static_assert(sizeof(BGSBipedObjectForm) == 0x0C);

    class TESBipedModelForm : public BaseFormComponent
    {
    public:
        TESModelTextureSwap worldModels[2];   // 04
        TESIcon             inventoryIcons[2];// 3C
        BGSMessageIcon      messageIcons[2];  // 4C
        TESModelRDT         constraintTemplate; // 64
    };
    static_assert(sizeof(TESBipedModelForm) == 0x78);

    class TESRaceForm : public BaseFormComponent
    {
    public:
        TESRace* race; // 04
    };
    static_assert(sizeof(TESRaceForm) == 0x08);

    class BGSSkinForm : public BaseFormComponent
    {
    public:
        TESObjectARMO* skin; // 04
    };
    static_assert(sizeof(BGSSkinForm) == 0x08);

    class BGSAttackDataForm : public BaseFormComponent
    {
    public:
        void* attackDataMap; // 04
    };
    static_assert(sizeof(BGSAttackDataForm) == 0x08);

    class BGSPerkRankArray : public BaseFormComponent
    {
    public:
        struct PerkRankData
        {
            BGSPerk*     perk; // 00
            std::int8_t  currentRank; // 04
            std::uint8_t pad05[3]; // 05
        };
        static_assert(sizeof(PerkRankData) == 0x08);

        PerkRankData* perks;     // 04
        std::uint32_t perkCount; // 08

        bool HasPerk(BGSPerk* a_perk) const noexcept
        {
            if (!a_perk || !perks) {
                return false;
            }
            for (std::uint32_t i = 0; i < perkCount; ++i) {
                if (perks[i].perk == a_perk) {
                    return true;
                }
            }
            return false;
        }

        bool AddPerk(BGSPerk* a_perk, std::int8_t a_rank = 1) noexcept
        {
            if (!a_perk || HasPerk(a_perk)) {
                return false;
            }
            auto* arr = static_cast<PerkRankData*>(FormHeap_Allocate(sizeof(PerkRankData) * (perkCount + 1)));
            if (!arr) {
                return false;
            }
            if (perks && perkCount > 0) {
                std::memcpy(arr, perks, sizeof(PerkRankData) * perkCount);
                FormHeap_Free(perks);
            }
            arr[perkCount] = PerkRankData{ a_perk, a_rank, {} };
            perks = arr;
            ++perkCount;
            return true;
        }

        bool RemovePerk(BGSPerk* a_perk) noexcept
        {
            if (!a_perk || !perks || !perkCount) {
                return false;
            }
            for (std::uint32_t i = 0; i < perkCount; ++i) {
                if (perks[i].perk == a_perk) {
                    for (std::uint32_t j = i; j + 1 < perkCount; ++j) {
                        perks[j] = perks[j + 1];
                    }
                    --perkCount;
                    return true;
                }
            }
            return false;
        }
    };
    static_assert(sizeof(BGSPerkRankArray) == 0x0C);

    class BGSOverridePackCollection : public BaseFormComponent
    {
    public:
        BGSListForm* spectatorOverRidePackList;      // 04
        BGSListForm* observeCorpseOverRidePackList;  // 08
        BGSListForm* guardWarnOverRidePackList;      // 0C
        BGSListForm* enterCombatOverRidePackList;    // 10
    };
    static_assert(sizeof(BGSOverridePackCollection) == 0x14);

    class TESSpellList : public BaseFormComponent
    {
    public:
        struct SpellData
        {
            SpellItem**    spells;         // 00
            void**         levSpells;      // 04
            TESShout**     shouts;         // 08
            std::uint32_t  numSpells;      // 0C
            std::uint32_t  numlevSpells;   // 10
            std::uint32_t  numShouts;      // 14

            std::optional<std::uint32_t> GetIndex(const SpellItem* a_spell) const noexcept
            {
                if (!a_spell || !spells) {
                    return std::nullopt;
                }
                for (std::uint32_t i = 0; i < numSpells; ++i) {
                    if (spells[i] == a_spell) {
                        return i;
                    }
                }
                return std::nullopt;
            }

            bool AddSpell(SpellItem* a_spell) noexcept
            {
                if (!a_spell || GetIndex(a_spell).has_value()) {
                    return false;
                }
                auto** newArr = static_cast<SpellItem**>(FormHeap_Allocate(sizeof(SpellItem*) * (numSpells + 1)));
                if (!newArr) {
                    return false;
                }
                if (spells && numSpells > 0) {
                    std::memcpy(newArr, spells, sizeof(SpellItem*) * numSpells);
                    FormHeap_Free(spells);
                }
                newArr[numSpells] = a_spell;
                spells = newArr;
                ++numSpells;
                return true;
            }

            bool RemoveSpell(SpellItem* a_spell) noexcept
            {
                auto idx = GetIndex(a_spell);
                if (!idx.has_value() || !spells) {
                    return false;
                }
                for (std::uint32_t i = *idx; i + 1 < numSpells; ++i) {
                    spells[i] = spells[i + 1];
                }
                --numSpells;
                return true;
            }
        };
        SpellData* actorEffects; // 04

        std::optional<std::uint32_t> GetIndex(const SpellItem* a_spell) const noexcept
        {
            return actorEffects ? actorEffects->GetIndex(a_spell) : std::nullopt;
        }
        bool AddSpell(SpellItem* a_spell) noexcept
        {
            if (!actorEffects) {
                actorEffects = calloc<SpellData>(1);
            }
            return actorEffects && actorEffects->AddSpell(a_spell);
        }
        bool RemoveSpell(SpellItem* a_spell) noexcept
        {
            return actorEffects && actorEffects->RemoveSpell(a_spell);
        }
    };
    static_assert(sizeof(TESSpellList) == 0x08);

    class TESContainer : public BaseFormComponent
    {
    public:
        struct ContainerObject
        {
            std::int32_t count; // 00
            TESForm*     obj;   // 04
            void*        itemExtra; // 08
        };
        ContainerObject** containerObjects;   // 04
        std::uint32_t     numContainerObjects;// 08

        template <class F>
        void ForEachContainerObject(F&& a_fn) const
        {
            if (!containerObjects) {
                return;
            }
            for (std::uint32_t i = 0; i < numContainerObjects; ++i) {
                if (containerObjects[i]) {
                    if (a_fn(*containerObjects[i]) == BSContainer::ForEachResult::kStop) {
                        break;
                    }
                }
            }
        }
    };
    static_assert(sizeof(TESContainer) == 0x0C);

    class TESAIForm : public BaseFormComponent
    {
    public:
        struct PackageList
        {
            TESPackage*  package;
            PackageList* next;
        };
        std::uint32_t aiData;       // 04
        std::uint16_t unk08[3];     // 08
        std::uint16_t pad0E;        // 0E
        PackageList   aiPackages;   // 10
    };
    static_assert(sizeof(TESAIForm) == 0x18);

    class TESActorBaseData : public BaseFormComponent
    {
    public:
        virtual void          Unk_04(std::uint32_t) {}
        virtual bool          GetFlag20000000() { return false; }
        virtual bool          GetFlag80000000() { return false; }
        virtual bool          Unk_07() { return true; }
        virtual BGSVoiceType* GetVoiceType() { return voiceType; }

        enum class Flag : std::uint32_t
        {
            kNone = 0,
            kFemale = 1u << 0,
            kEssential = 1u << 1,
            kIsChargenFacePreset = 1u << 2,
            kRespawn = 1u << 3,
            kAutoCalcStats = 1u << 4,
            kUnique = 1u << 5,
            kDoesntAffectStealthMeter = 1u << 6,
            kPCLevelMult = 1u << 7,
            kProtected = 1u << 11,
            kSummonable = 1u << 14,
            kDoesntBleed = 1u << 16,
            kBleedoutOverride = 1u << 18,
            kOppositeGenderAnims = 1u << 19,
            kSimpleActor = 1u << 20,
            kGhost = 1u << 29,
            kInvulnerable = 1u << 31
        };

        struct FactionRank
        {
            TESFaction*  faction; // 00
            std::int8_t  rank;    // 04
            std::uint8_t pad05[3];// 05
        };

        REX::EnumSet<Flag, std::uint32_t> actorFlags;  // 04
        std::uint16_t magickaOffset;                   // 08
        std::uint16_t staminaOffset;                   // 0A
        std::uint16_t level;                           // 0C
        std::uint16_t calcLevelMin;                    // 0E
        std::uint16_t calcLevelMax;                    // 10
        std::uint16_t speedMult;                       // 12
        std::uint16_t baseDisposition;                 // 14
        std::uint16_t templateUseFlags;                // 16
        std::uint16_t healthOffset;                    // 18
        std::uint16_t bleedoutOverride;                // 1A
        std::uint32_t unk1C;                           // 1C
        BGSVoiceType* voiceType;                       // 20
        TESForm*      baseTemplateForm;                // 24
        std::uint32_t unk28;                           // 28
        BSTArray<FactionRank> factions;                // 2C
    };
    static_assert(sizeof(TESActorBaseData) == 0x38);

    class ActorValueOwner
    {
    public:
        virtual ~ActorValueOwner() = default;
        virtual float GetActorValue(ActorValue a_av) { (void)a_av; return 0.0f; }
        virtual float GetPermanentActorValue(ActorValue a_av) { (void)a_av; return 0.0f; }
        virtual float GetBaseActorValue(ActorValue a_av) { (void)a_av; return 0.0f; }
        virtual void  SetBaseActorValue(ActorValue a_av, float a_val) { (void)a_av; (void)a_val; }
        virtual void  ModActorValue(ActorValue a_av, float a_val) { (void)a_av; (void)a_val; }
        virtual void  RestoreActorValue(ACTOR_VALUE_MODIFIER a_mod, ActorValue a_av, float a_val) { (void)a_mod; (void)a_av; (void)a_val; }
        virtual void  SetActorValue(ActorValue a_av, float a_val) { SetBaseActorValue(a_av, a_val); }
        virtual bool  GetIsPlayerOwner() const { return false; }
    };
    static_assert(sizeof(ActorValueOwner) == 0x04);

    class TESReactionForm : public BaseFormComponent
    {
    public:
        struct GroupReaction
        {
            TESFaction*   form;                // 00
            std::int32_t  reaction;            // 04
            std::uint32_t fightReaction;       // 08
        };
        BSSimpleList<GroupReaction*> reactions; // 04
        std::uint8_t                 groupFormType; // 0C
        std::uint8_t                 pad0D[3]; // 0D
    };
    static_assert(sizeof(TESReactionForm) == 0x10);

    class TESImageSpaceModifiableForm : public BaseFormComponent
    {
    public:
        TESImageSpaceModifier* imageSpaceModifying; // 04
    };
    static_assert(sizeof(TESImageSpaceModifiableForm) == 0x08);

    class BGSIdleCollection : public BaseFormComponent
    {
    public:
        std::int8_t   idleFlags;       // 04
        std::int8_t   idleCount;       // 05
        std::uint16_t pad06;           // 06
        TESIdleForm** idles;           // 08
        float         timerCheckForIdle; // 0C

        static BGSIdleCollection* Create() noexcept;
        bool AddIdle(TESIdleForm* a_idle) noexcept;
        bool RemoveIdle(TESIdleForm* a_idle) noexcept;
    };
    static_assert(sizeof(BGSIdleCollection) == 0x10);

    class BSMaterialObject
    {
    public:
        struct DIRECTIONAL_DATA
        {
            enum class Flag : std::uint32_t
            {
                kNone = 0,
                kSnow = 1 << 0
            };

            float         falloffScale;     // 00
            float         falloffBias;      // 04
            float         noiseUVScale;     // 08
            float         materialUVScale;  // 0C
            NiPoint3      ProjectionDir;    // 10
            float         normalDampener;   // 1C
            NiColor       singlePassColor;  // 20
            REX::EnumSet<Flag, std::uint32_t> flags; // 2C
        };
        static_assert(sizeof(DIRECTIONAL_DATA) == 0x30);

        virtual ~BSMaterialObject() = default;
        virtual void EnsureLoaded() {}

        DIRECTIONAL_DATA directionalData; // 04
        BSTArray<void*>  properties;      // 34
    };
    static_assert(sizeof(BSMaterialObject) == 0x40);

    // =========================================================================
    // TESLeveledList (verified 32-bit LE ABI, size 0x14)
    // =========================================================================
    struct CALCED_OBJECT
    {
        TESForm*      form;      // 00
        std::uint16_t count;     // 04
        std::uint16_t pad06;     // 06
        std::uint32_t unk08;     // 08
        std::uint32_t unk0C;     // 0C
        float         unk10;     // 10
    };
    static_assert(sizeof(CALCED_OBJECT) == 0x14);

    class TESLeveledList : public BaseFormComponent
    {
    public:
        struct LEVELED_OBJECT
        {
            TESForm*      form;      // 00
            std::uint16_t count;     // 04
            std::uint16_t level;     // 06
            void*         itemExtra; // 08
        };
        static_assert(sizeof(LEVELED_OBJECT) == 0x0C);

        virtual std::uint8_t GetChanceNone() { return chanceNone; }
        virtual bool         GetMultCalc() { return (llFlags & 2) != 0; }
        virtual std::int32_t GetLevDifferenceMax() { return 0; }
        virtual bool         GetCanContainFormsOfType(FormType) const { return false; }

        LEVELED_OBJECT* entries;      // 04
        std::int8_t     chanceNone;   // 08
        std::uint8_t    llFlags;      // 09
        std::uint8_t    numEntries;   // 0A
        std::uint8_t    unk0B;        // 0B
        void*           unk0C;        // 0C
        TESGlobal*      chanceGlobal; // 10

        bool CalculateCurrentFormList(std::uint16_t a_level, std::int16_t a_count, BSScrapArray<CALCED_OBJECT>& a_out, bool a_ignoreChance = false, bool a_unk = true) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_level; (void)a_count; (void)a_out; (void)a_ignoreChance; (void)a_unk;
            return false;
#else
            using fn_t = bool(__thiscall*)(TESLeveledList*, std::uint16_t, std::uint16_t, BSScrapArray<CALCED_OBJECT>&, bool, bool);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESLeveledList_Calculate))(
                this, a_level, static_cast<std::uint16_t>(a_count), a_out, a_ignoreChance, a_unk);
#endif
        }
    };
    static_assert(sizeof(TESLeveledList) == 0x14);

    // =========================================================================
    // TESFile (verified 32-bit LE ABI, size 0x434)
    // =========================================================================
    class TESFile
    {
    public:
        std::uint8_t   pad000[0x20];       // 000
        char           fileName[0x104];    // 020
        char           path[0x104];        // 124
        std::uint8_t   pad228[0x1BC];      // 228
        std::uint32_t  recordFlags;        // 3E4
        std::uint8_t   pad3E8[0x14];       // 3E8
        std::uint32_t  masterCount;        // 3FC
        TESFile**      masterPtrs;         // 400
        std::uint32_t  unk404;             // 404
        std::uint32_t  unk408;             // 408
        std::uint8_t   compileIndex;       // 40C
        std::uint8_t   pad40D[3];          // 40D
        BSString       createdBy;          // 410
        BSString       summary;            // 418
        std::uint8_t   pad420[0x14];       // 420

        const char*   GetFilename() const noexcept { return fileName; }
        std::uint8_t  GetCompileIndex() const noexcept { return compileIndex; }
        bool          IsLight() const noexcept { return false; } // LE has no ESL plugins
        std::uint16_t GetSmallFileCompileIndex() const noexcept { return 0; }
        bool          IsFormInMod(FormID a_formID) const noexcept { return compileIndex != 0xFF && (a_formID >> 24) == compileIndex; }
        const char*   GetAuthor() const noexcept { return createdBy.c_str(); }
        const char*   GetDescription() const noexcept { return summary.c_str(); }
    };
    static_assert(offsetof(TESFile, fileName) == 0x020);
    static_assert(offsetof(TESFile, masterPtrs) == 0x400);
    static_assert(offsetof(TESFile, compileIndex) == 0x40C);
    static_assert(sizeof(TESFile) == 0x434);

    // =========================================================================
    // TESForm (verified 32-bit LE ABI, size 0x14)
    // =========================================================================
    class TESForm : public BaseFormComponent
    {
    public:
        static constexpr auto FORMTYPE = FormType::None;

        struct TESFileArray
        {
            TESFile**     files;
            std::uint32_t numFiles;
        };

        enum RecordFlags : std::uint32_t
        {
            kMaster = 1u << 0,
            kAltered = 1u << 1,
            kInitialized = 1u << 3,
            kNonPlayable = 1u << 2,
            kDeleted = 1u << 5,
            kKnown = 1u << 6,
            kDisabled = 1u << 11,
            kIgnored = 1u << 12,
            kTemporary = 1u << 14,
            kPersistent = 1u << 10,
            kIgnoreFriendlyHits = 1u << 20,
            kMarker = 1u << 23
        };

        virtual void           InitializeData() {}                                          // 04
        virtual void           ClearData() {}                                               // 05
        virtual bool           Load(TESFile*) { return true; }                              // 06
        virtual bool           LoadPartial(TESFile*) { return true; }                       // 07
        virtual bool           LoadEdit(TESFile*) { return true; }                          // 08
        virtual TESForm*       CreateDuplicateForm(bool, void*) { return nullptr; }         // 09
        virtual bool           AddChange(std::uint32_t) { return false; }                   // 0A
        virtual void           RemoveChange(std::uint32_t) {}                               // 0B
        virtual bool           FindInFileFast(TESFile*) { return false; }                   // 0C
        virtual bool           CheckSaveGame(void*) { return true; }                        // 0D
        virtual void           SaveGame(void*) {}                                           // 0E
        virtual void           LoadGame(void*) {}                                           // 0F
        virtual void           InitLoadGame(void*) {}                                       // 10
        virtual void           FinishLoadGame(void*) {}                                     // 11
        virtual void           Revert(void*) {}                                             // 12
        virtual void           InitItemImpl() {}                                            // 13
        virtual TESFile*       GetDescriptionOwnerFile() const { return nullptr; }          // 14
        virtual FormType       GetSavedFormType() const { return formType; }                // 15
        virtual void           GetFormDetailedString(char*, std::uint32_t) {}               // 16
        virtual bool           GetKnown() const { return (formFlags & kKnown) != 0; }       // 17
        virtual bool           GetRandomAnim() const { return false; }                      // 18
        virtual bool           GetPlayable() const { return (formFlags & kNonPlayable) == 0; } // 19
        virtual bool           IsHeadingMarker() const { return false; }                    // 1A
        virtual bool           GetDangerous() const { return false; }                       // 1B
        virtual bool           QHasCurrents() const { return false; }                       // 1C
        virtual bool           GetObstacle() const { return false; }                        // 1D
        virtual bool           QIsLODLandObject() const { return false; }                   // 1E
        virtual bool           GetOnLocalMap() const { return false; }                      // 1F
        virtual bool           GetMustUpdate() const { return false; }                      // 20
        virtual void           SetOnLocalMap(bool) {}                                       // 21
        virtual bool           GetIgnoredBySandbox() const { return false; }                // 22
        virtual void           SetDelete(bool) {}                                           // 23
        virtual void           SetAltered(bool) {}                                          // 24
        virtual void           SaveObjectBound() {}                                         // 25
        virtual void           LoadObjectBound(TESFile*) {}                                 // 26
        virtual bool           IsBoundObject() const { return false; }                      // 27
        virtual bool           IsObject() const { return false; }                           // 28
        virtual bool           IsMagicItem() const { return false; }                        // 29
        virtual bool           IsWater() const { return false; }                            // 2A
        virtual TESObjectREFR* AsReference1() { return nullptr; }                           // 2B
        virtual const TESObjectREFR* AsReference2() const { return nullptr; }               // 2C
        virtual std::uint32_t  GetRefCount() const { return 0; }                            // 2D
        virtual const char*    GetTextForParsedSubTag(const BSFixedString&) const { return nullptr; } // 2E
        virtual void           Copy(TESForm*) {}                                            // 2F
        virtual std::int32_t   Compare(TESForm*) { return 0; }                              // 30
        virtual bool           BelongsInGroup(void*, bool, bool) { return false; }          // 31
        virtual const char*    GetFormEditorID() const { return ""; }                       // 32
        virtual bool           SetFormEditorID(const char*) { return true; }                // 33
        virtual bool           IsParentForm() { return false; }                             // 34
        virtual bool           IsParentFormTree() { return false; }                         // 35
        virtual bool           IsFormTypeChild(FormType) { return false; }                  // 36
        virtual bool           Activate(TESObjectREFR*, TESObjectREFR*, std::uint8_t, TESForm*, std::int32_t) { return false; } // 37
        virtual void           SetFormID(FormID, bool) {}                                   // 38
        virtual const char*    GetObjectTypeName() const { return ""; }                     // 39
        virtual bool           QAvailableInGame() const { return true; }                    // 3A

        TESFileArray* sourceFiles; // 04
        std::uint32_t formFlags;   // 08
        FormID        formID;      // 0C
        std::uint16_t inGameFormFlags; // 10
        FormType      formType;    // 12
        std::uint8_t  pad13;       // 13

        FormID   GetFormID() const noexcept { return formID; }
        FormID   GetLocalFormID() const noexcept { return formID & 0x00FFFFFF; }
        FormType GetFormType() const noexcept { return formType; }
        bool     Is(FormType a_type) const noexcept { return formType == a_type; }
        template <class... Args>
        bool     Is(FormType a_first, Args... a_rest) const noexcept { return Is(a_first) || Is(a_rest...); }
        bool     IsNot(FormType a_type) const noexcept { return formType != a_type; }
        template <class... Args>
        bool     IsNot(FormType a_first, Args... a_rest) const noexcept { return IsNot(a_first) && IsNot(a_rest...); }

        bool IsDynamicForm() const noexcept { return (formID >> 24) == 0xFF; }
        bool IsDeleted() const noexcept { return (formFlags & kDeleted) != 0; }
        bool IsDisabled() const noexcept { return (formFlags & kDisabled) != 0; }
        bool IsIgnored() const noexcept { return (formFlags & kIgnored) != 0; }
        bool IsPersistent() const noexcept { return (formFlags & kPersistent) != 0; }
        bool IsPlayerRef() const noexcept { return formID == 0x14; }
        bool IsActor() const noexcept { return formType == FormType::ActorCharacter; }
        bool IsKey() const noexcept { return formType == FormType::KeyMaster; }
        bool IsWeapon() const noexcept { return formType == FormType::Weapon; }
        bool IsAmmo() const noexcept { return formType == FormType::Ammo; }
        bool IsArmor() const noexcept { return formType == FormType::Armor; }
        bool IsBook() const noexcept { return formType == FormType::Book; }
        bool IsSoulGem() const noexcept { return formType == FormType::SoulGem; }
        bool IsGold() const noexcept { return formID == 0x0F; }
        bool IsLockpick() const noexcept { return formID == 0x0A; }
        bool IsInventoryObject() const noexcept;
        bool IsSkooma() const noexcept { return formID == 0x057A7A; }

        const char* GetName() const noexcept;
        std::int32_t GetGoldValue() const noexcept;
        float GetWeight() const noexcept;
        bool HasKeywordInArray(const std::vector<BGSKeyword*>& a_keywords, bool a_matchAll) const noexcept;
        bool HasKeywordInList(BGSListForm* a_list, bool a_matchAll) const noexcept;
        bool HasKeywordByEditorID(std::string_view a_editorID) const noexcept;
        BGSKeywordForm* AsKeywordForm() noexcept;
        const BGSKeywordForm* AsKeywordForm() const noexcept;
        TESObjectREFR* AsReference() noexcept { return AsReference1(); }
        const TESObjectREFR* AsReference() const noexcept { return AsReference2(); }

        TESFile* GetFile(std::int32_t a_idx = -1) const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_idx;
            return nullptr;
#else
            using fn_t = TESFile*(__thiscall*)(const TESForm*, std::int32_t);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESForm_GetFile))(this, a_idx);
#endif
        }

        template <class T>
        T* As() noexcept
        {
            if constexpr (std::is_same_v<T, TESForm>) {
                return this;
            } else if constexpr (std::is_base_of_v<TESForm, T>) {
                if constexpr (T::FORMTYPE != FormType::None) {
                    if (formType == T::FORMTYPE) {
                        return static_cast<T*>(this);
                    }
                }
                return skyrim_cast<T*>(this);
            } else {
                return skyrim_cast<T*>(this);
            }
        }

        template <class T>
        const T* As() const noexcept
        {
            return const_cast<TESForm*>(this)->As<T>();
        }

        static TESForm* LookupByID(FormID a_formID) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_formID;
            return nullptr;
#else
            using fn_t = TESForm*(__cdecl*)(FormID);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_LookupFormByID))(a_formID);
#endif
        }

        template <class T>
        static T* LookupByID(FormID a_formID) noexcept
        {
            auto* f = LookupByID(a_formID);
            return f ? f->As<T>() : nullptr;
        }

        static TESForm* LookupByEditorID(const std::string_view& a_editorID) noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            (void)a_editorID;
            return nullptr;
#else
            if (a_editorID.empty()) {
                return nullptr;
            }
            std::string tmp(a_editorID);
            using fn_t = TESForm*(__cdecl*)(const char*);
            return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_LookupFormByEditorID))(tmp.c_str());
#endif
        }

        template <class T>
        static T* LookupByEditorID(const std::string_view& a_editorID) noexcept
        {
            auto* f = LookupByEditorID(a_editorID);
            return f ? f->As<T>() : nullptr;
        }
    };
    static_assert(sizeof(TESForm) == 0x14);

    // =========================================================================
    // TESObject & TESBoundObject (verified 32-bit LE ABI, size 0x20)
    // =========================================================================
    class TESObject : public TESForm
    {
    public:
        virtual void          Unk_3B() {}
        virtual bool          IsBoundAnimObject() { return false; }
        virtual void*         GetWaterType() const { return nullptr; }
        virtual bool          IsAutoCalc() const { return false; }
        virtual void          SetAutoCalc(bool) {}
        virtual NiAVObject*   Clone3D(TESObjectREFR*, bool) { return nullptr; }
        virtual void          UnClone3D(TESObjectREFR*) {}
        virtual bool          IsMarker() { return false; }
        virtual bool          IsOcclusionMarker() { return false; }
        virtual bool          ReplaceModel() { return false; }
        virtual std::uint32_t IncRef() { return 0; }
        virtual std::uint32_t DecRef() { return 0; }
        virtual NiAVObject*   LoadGraphics(TESObjectREFR*) { return nullptr; }
    };
    static_assert(sizeof(TESObject) == 0x14);

    class TESBoundObject : public TESObject
    {
    public:
        struct BOUND_DATA
        {
            std::int16_t x;
            std::int16_t y;
            std::int16_t z;
        };
        struct ObjectBounds
        {
            BOUND_DATA boundMin; // 00
            BOUND_DATA boundMax; // 06
        };

        virtual void          SetObjectVoiceType(BGSVoiceType*) {}
        virtual BGSVoiceType* GetObjectVoiceType() const { return nullptr; }
        virtual NiAVObject*   Clone3D(TESObjectREFR*) { return nullptr; }
        virtual bool          ReplaceModel(const char*) { return false; }
        virtual bool          GetActivateText(TESObjectREFR*, BSString&) { return false; }
        virtual bool          CalculateDoFavor(Actor*, bool, TESObjectREFR*, float) { return false; }
        virtual void          HandleRemoveItemFromContainer(TESObjectREFR*) {}
        virtual void          OnRemove3D(NiAVObject*) {}
        virtual void          OnCheckModels() {}
        virtual void          OnCopyReference() {}
        virtual void          OnFinishScale() {}

        ObjectBounds boundData; // 14
    };
    static_assert(sizeof(TESBoundObject) == 0x20);

    class TESBoundAnimObject : public TESBoundObject {};
    static_assert(sizeof(TESBoundAnimObject) == 0x20);

    class BGSStoryManagerTreeForm : public TESForm
    {
    public:
        std::uint32_t lastVisitorID; // 14
    };
    static_assert(sizeof(BGSStoryManagerTreeForm) == 0x18);

    // =========================================================================
    // Concrete Form Classes (verified 32-bit LE layouts)
    // =========================================================================
    class BGSKeyword : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Keyword;
        BSString formEditorID; // 14
    };
    static_assert(sizeof(BGSKeyword) == 0x1C);

    class BGSColorForm : public TESForm, public TESFullName
    {
    public:
        static constexpr auto FORMTYPE = FormType::ColorForm;
        Color         color; // 1C
        std::uint32_t flags; // 20
    };
    static_assert(sizeof(BGSColorForm) == 0x24);

    class TESGlobal : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Global;
        BSString      formEditorID; // 14
        std::uint8_t  type;         // 1C
        std::uint8_t  pad1D[3];     // 1D
        float         value;        // 20
    };
    static_assert(sizeof(TESGlobal) == 0x24);

    class BGSListForm : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::FormList;
        BSTArray<TESForm*>  forms;            // 14
        BSTArray<FormID>*   scriptAddedTempForms; // 20
        std::uint32_t       scriptAddedFormCount; // 24

        void AddForm(TESForm* a_form) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BGSListForm*, TESForm*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BGSListForm_AddForm))(this, a_form);
#else
            (void)a_form;
#endif
        }
        void RemoveForm(TESForm* a_form) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BGSListForm*, TESForm*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BGSListForm_RemoveForm))(this, a_form);
#else
            (void)a_form;
#endif
        }
        void RevertList() noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(BGSListForm*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_BGSListForm_RevertList))(this);
#endif
        }
        bool HasForm(const TESForm* a_form) const noexcept;
        bool HasForm(FormID a_formID) const noexcept;
        bool ContainsOnlyType(FormType a_type) const noexcept
        {
            bool any = false;
            bool ok = true;
            ForEachForm([&](const TESForm& a_form) {
                any = true;
                if (a_form.GetFormType() != a_type) {
                    ok = false;
                    return BSContainer::ForEachResult::kStop;
                }
                return BSContainer::ForEachResult::kContinue;
            });
            return any && ok;
        }
        template <class F>
        void ForEachForm(F&& a_fn) const
        {
            for (auto* f : forms) {
                if (!f) {
                    continue;
                }
                if constexpr (std::invocable<F, TESForm*>) {
                    if (a_fn(f) == BSContainer::ForEachResult::kStop) {
                        return;
                    }
                } else {
                    if (a_fn(*f) == BSContainer::ForEachResult::kStop) {
                        return;
                    }
                }
            }
            if (scriptAddedTempForms) {
                for (auto id : *scriptAddedTempForms) {
                    if (auto* f = TESForm::LookupByID(id)) {
                        if constexpr (std::invocable<F, TESForm*>) {
                            if (a_fn(f) == BSContainer::ForEachResult::kStop) {
                                return;
                            }
                        } else {
                            if (a_fn(*f) == BSContainer::ForEachResult::kStop) {
                                return;
                            }
                        }
                    }
                }
            }
        }
    };
    static_assert(sizeof(BGSListForm) == 0x28);

    class BGSArtObject : public TESBoundObject, public TESModelTextureSwap
    {
    public:
        static constexpr auto FORMTYPE = FormType::ArtObject;
        std::uint32_t type; // 3C
    };
    static_assert(sizeof(BGSArtObject) == 0x40);

    class BGSReferenceEffect : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::ReferenceEffect;
        struct Data
        {
            BGSArtObject*    artObject;    // 00 (14)
            TESEffectShader* effectShader; // 04 (18)
            std::uint32_t    flags;        // 08 (1C)
        } data; // 14
    };
    static_assert(sizeof(BGSReferenceEffect) == 0x20);

    class BGSAssociationType : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::AssociationType;
        BSFixedString associationLabels[4]; // 14 (parentM, parentF, childM, childF)
        std::uint32_t flags;                // 24
    };
    static_assert(sizeof(BGSAssociationType) == 0x28);

    class BGSRelationship : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Relationship;
        TESNPC*             npc1;      // 14
        TESNPC*             npc2;      // 18
        BGSAssociationType* assocType; // 1C
        std::uint8_t        level;     // 20
        std::uint8_t        unk21;     // 21
        std::uint8_t        unk22;     // 22
        std::uint8_t        flags;     // 23

        static BGSRelationship* GetRelationship(TESNPC* a_npc1, TESNPC* a_npc2) noexcept;
    };
    static_assert(sizeof(BGSRelationship) == 0x24);

    class BGSDebris : public TESForm, public BGSPreloadable
    {
    public:
        static constexpr auto FORMTYPE = FormType::Debris;
        BSSimpleList<void*> models; // 18
    };
    static_assert(sizeof(BGSDebris) == 0x20);

    class BGSFootstepSet : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::FootstepSet;
        BSTArray<void*> entries[5]; // 14
    };
    static_assert(sizeof(BGSFootstepSet) == 0x50);

    class BGSImpactDataSet : public TESForm, public BGSPreloadable
    {
    public:
        static constexpr auto FORMTYPE = FormType::ImpactDataSet;
        std::uint32_t impactMap[8]; // 18 (BSTHashMap<BGSMaterialType*, BGSImpactData*>)
    };
    static_assert(sizeof(BGSImpactDataSet) == 0x38);

    class BGSLightingTemplate : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::LightingMaster;
        struct DirectionalAmbientLightingColors
        {
            Color directionalX[2];
            Color directionalY[2];
            Color directionalZ[2];
            Color specular;
            float fresnelPower;
        };
        static_assert(sizeof(DirectionalAmbientLightingColors) == 0x20);

        struct INTERIOR_DATA
        {
            Color         ambient;
            Color         directional;
            Color         fogColorNear;
            float         fogNear;
            float         fogFar;
            std::uint32_t directionalXY;
            std::uint32_t directionalZ;
            float         directionalFade;
            float         clipDist;
            float         fogPower;
            DirectionalAmbientLightingColors directionalAmbientLightingColors;
            Color         fogColorFar;
            float         fogClamp;
            float         lightFadeStart;
            float         lightFadeEnd;
            std::uint32_t lightingTemplateInheritanceFlags;
        };
        static_assert(sizeof(INTERIOR_DATA) == 0x5C);

        INTERIOR_DATA                    data;                              // 14
        std::uint32_t                    pad70;                             // 70
        DirectionalAmbientLightingColors directionalAmbientLightingColors;  // 74
    };
    static_assert(sizeof(BGSLightingTemplate) == 0x94);

    class BGSMaterialObject : public TESForm, public TESModel, public BSMaterialObject
    {
    public:
        static constexpr auto FORMTYPE = FormType::MaterialObject;
        BSTArray<void*> fileData; // 68
    };
    static_assert(sizeof(BGSMaterialObject) == 0x74);

    class BGSMessage : public TESForm, public TESFullName, public TESDescription
    {
    public:
        static constexpr auto FORMTYPE = FormType::Message;
        TESForm*                    icon;         // 28
        TESQuest*                   ownerQuest;   // 2C
        BSSimpleList<BSFixedString> menuButtons;  // 30
        std::uint32_t               flags;        // 38
        std::uint32_t               displayTime;  // 3C
    };
    static_assert(sizeof(BGSMessage) == 0x40);

    class BGSSoundDescriptorForm : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::SoundRecord;
        void*         vtbl14;           // 14 (BSISoundDescriptor)
        void*         soundDescriptor;  // 18 (BGSStandardSoundDef*)
        BSFixedString formEditorID;     // 1C
    };
    static_assert(sizeof(BGSSoundDescriptorForm) == 0x20);

    class TESSound : public TESBoundAnimObject
    {
    public:
        static constexpr auto FORMTYPE = FormType::Sound;
        BGSSoundDescriptorForm* descriptor; // 20
        std::uint8_t            pad24[8];   // 24
    };

    class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Location;
        BGSLocation*  parentLoc;     // 28
        TESFaction*   unreportedCrimeFaction; // 2C
        void*         musicType;     // 30
        ObjectRefHandle worldLocMarker; // 34
        float         worldLocRadius;// 38
        ObjectRefHandle horseLocMarker; // 3C
        BSTArray<void*> specialRefs; // 40
        BSTArray<void*> uniqueNPCs;  // 4C
        void*         overrideData;  // 58
        void*         promoteRefsTask; // 5C
        BSTArray<void*> promotedRefs; // 60
        std::int32_t  loadedCount;   // 6C
        std::uint32_t fileOffset;    // 70
        BSTArray<void*> keywordData; // 74
        std::uint32_t lastChecked;   // 80
        bool          cleared;       // 84
        bool          everCleared;   // 85
        std::uint16_t pad86;         // 86
    };
    static_assert(sizeof(BGSLocation) == 0x88);

    class BGSPerkEntry
    {
    public:
        virtual bool          CheckConditionFilters(std::uint32_t, TESForm**) { return false; } // 00
        virtual std::uint32_t GetFunction() { return 0; }                                       // 01
        virtual void*         GetFunctionData() const { return nullptr; }                       // 02
        virtual ~BGSPerkEntry() = default;                                                      // 03
        virtual std::uint32_t GetType() const = 0;                                              // 04
        virtual void          ClearData() {}                                                    // 05
        virtual void          InitItem(TESFile*) {}                                             // 06
        virtual bool          Load(TESFile*) { return true; }                                   // 07
        virtual void          SetParent(BGSPerk*) {}                                            // 08
        virtual std::uint16_t GetID() const { return 0; }                                       // 09
        virtual void          ApplyPerkEntry(Actor* a_actor) = 0;                               // 0A (verified TESV 1.9.32)
        virtual void          RemovePerkEntry(Actor* a_actor) = 0;                              // 0B (verified TESV 1.9.32)

        std::uint8_t  rank;     // 04
        std::uint8_t  priority; // 05
        std::uint16_t type;     // 06
    };

    class BGSPerk : public TESForm, public TESFullName, public TESDescription, public TESIcon
    {
    public:
        static constexpr auto FORMTYPE = FormType::Perk;
        struct Data
        {
            bool         trait;
            std::int8_t  level;
            std::int8_t  numRanks;
            bool         playable;
            bool         hidden;
        } data;                         // 30
        std::uint8_t            pad35[3];    // 35
        TESCondition            perkConditions; // 38
        BSTArray<BGSPerkEntry*> perkEntries; // 3C
        BGSPerk*                nextPerk;    // 48
    };
    static_assert(sizeof(BGSPerk) == 0x4C);

    class TESAmmo : public TESBoundObject,
                    public TESFullName,
                    public TESModelTextureSwap,
                    public TESIcon,
                    public BGSMessageIcon,
                    public TESValueForm,
                    public BGSDestructibleObjectForm,
                    public BGSPickupPutdownSounds,
                    public TESDescription,
                    public BGSKeywordForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Ammo;
        struct AMMO_DATA
        {
            enum class Flag : std::uint32_t
            {
                kNone = 0,
                kIgnoresNormalWeaponResistance = 1 << 0,
                kNonPlayable = 1 << 1,
                kNonBolt = 1 << 2
            };
            BGSProjectile*                   projectile; // 00 (8C)
            REX::EnumSet<Flag, std::uint32_t> flags;     // 04 (90)
            float                            damage;     // 08 (94)
        } data;                    // 8C
        BSFixedString shortDesc;   // 98

        bool IsBolt() const noexcept { return data.flags.none(AMMO_DATA::Flag::kNonBolt); }
    };
    static_assert(sizeof(TESAmmo) == 0x9C);

    class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Armature;
        struct OBJ_ARMA
        {
            std::int8_t   priorities[2];
            std::int8_t   modelRange[2];
            std::int8_t   unused;
            std::int8_t   detectionSoundValue;
            std::uint8_t  pad06;
            std::uint8_t  pad07;
            float         weaponAdjust;
        } data;                               // 28
        TESModelTextureSwap bipedModels[2];   // 34
        TESModelTextureSwap bipedModel1stPersons[2]; // 6C
        BGSTextureSet*      skinTextures[2];  // A4
        BGSListForm*        skinTextureSwapLists[2]; // AC
        BSTArray<TESRace*>  additionalRaces;  // B4
        BGSFootstepSet*     footstepSet;      // C0
        BGSArtObject*       artObject;        // C4

        bool IsValidRace(TESRace* a_race) const noexcept;
        void GetNodeName(char* a_dstBuff, TESObjectREFR* a_refr, TESObjectARMO* a_armor, float a_weightOverride = -1.0f) const noexcept;
    };
    static_assert(sizeof(TESObjectARMA) == 0xC8);

    class TESObjectARMO : public TESBoundObject,
                          public TESFullName,
                          public TESRaceForm,
                          public TESEnchantableForm,
                          public TESValueForm,
                          public TESWeightForm,
                          public BGSDestructibleObjectForm,
                          public BGSPickupPutdownSounds,
                          public TESBipedModelForm,
                          public BGSEquipType,
                          public BGSBipedObjectForm,
                          public BGSBlockBashData,
                          public BGSKeywordForm,
                          public TESDescription
    {
    public:
        static constexpr auto FORMTYPE = FormType::Armor;
        std::uint32_t            armorRating;   // 110
        BSTArray<TESObjectARMA*> armorAddons;   // 114
        TESObjectARMO*           templateArmor; // 120

        TESObjectARMA* GetArmorAddon(TESRace* a_race) const noexcept
        {
            for (auto* addon : armorAddons) {
                if (addon && addon->IsValidRace(a_race)) {
                    return addon;
                }
            }
            return nullptr;
        }

        TESObjectARMA* GetArmorAddonByMask(TESRace* a_race, BIPED_MODEL::BipedObjectSlot a_slot) const noexcept
        {
            for (auto* addon : armorAddons) {
                if (addon && addon->IsValidRace(a_race) && addon->HasPartOf(a_slot)) {
                    return addon;
                }
            }
            return nullptr;
        }
    };
    static_assert(offsetof(TESObjectARMO, armorRating) == 0x110);
    static_assert(sizeof(TESObjectARMO) == 0x124);

    class TESObjectWEAP : public TESBoundObject,
                          public TESFullName,
                          public TESModelTextureSwap,
                          public TESIcon,
                          public TESEnchantableForm,
                          public TESValueForm,
                          public TESWeightForm,
                          public TESAttackDamageForm,
                          public BGSDestructibleObjectForm,
                          public BGSEquipType,
                          public BGSPreloadable,
                          public BGSMessageIcon,
                          public BGSPickupPutdownSounds,
                          public BGSBlockBashData,
                          public BGSKeywordForm,
                          public TESDescription
    {
    public:
        static constexpr auto FORMTYPE = FormType::Weapon;
        struct Data
        {
            std::uint32_t unk00;
            float         speed;
            float         reach;
            float         minRange;
            float         maxRange;
            float         animationAttackMult;
            float         unk18;
            float         staggerValue;
            std::uint32_t hitBehavior;
            ActorValue    skill;
            ActorValue    resistance;
            std::uint16_t flags2;
            std::uint8_t  baseVATSToHitChance;
            std::uint8_t  attackAnimation;
            std::uint8_t  numProjectiles;
            std::uint8_t  animationType;
            std::uint8_t  flags;
            std::uint8_t  unk33;
        } weaponData;                              // C0
        struct CriticalData
        {
            float         prcntMult;
            SpellItem*    effect;
            std::uint16_t damage;
            std::uint8_t  flags;
            std::uint8_t  pad0B;
        } criticalData;                            // F4
        TESForm*                equipSlotOrScope;  // 100
        BGSSoundDescriptorForm* attackSound;       // 104
        BGSSoundDescriptorForm* attackSound2D;     // 108
        BGSSoundDescriptorForm* attackLoopSound;   // 10C
        BGSSoundDescriptorForm* attackFailSound;   // 110
        BGSSoundDescriptorForm* idleSound;         // 114
        BGSSoundDescriptorForm* equipSound;        // 118
        BGSSoundDescriptorForm* unequipSound;      // 11C
        BGSImpactDataSet*       impactDataSet;     // 120
        TESObjectSTAT*          firstPersonModelObject; // 124
        TESObjectWEAP*          templateWeapon;    // 128
        BSFixedString           embeddedNode;      // 12C
        std::uint32_t           soundLevel;        // 130

        bool IsMelee() const noexcept { return weaponData.animationType >= 1 && weaponData.animationType <= 6; }
        bool IsRanged() const noexcept { return weaponData.animationType == 7 || weaponData.animationType == 8 || weaponData.animationType == 9; }
        bool IsBow() const noexcept { return weaponData.animationType == 7; }
        bool IsStaff() const noexcept { return weaponData.animationType == 8; }
        bool IsCrossbow() const noexcept { return weaponData.animationType == 9; }
        class NiAVObject* GetFireNode(class NiAVObject* a_root) const noexcept;
    };
    static_assert(sizeof(TESObjectWEAP) == 0x134);

    struct OBJ_BOOK
    {
        enum class Flag : std::uint8_t
        {
            kNone = 0,
            kAdvancesActorValue = 1 << 0,
            kCantTake = 1 << 1,
            kTeachesSpell = 1 << 2,
            kHasBeenRead = 1 << 3
        };
        enum class Type : std::uint8_t
        {
            kBookTome = 0,
            kNoteScroll = 0xFF
        };
        union Teaches
        {
            ActorValue actorValueToAdvance;
            SpellItem* spell;
        };

        REX::EnumSet<Flag, std::uint8_t> flags; // 00
        Type                             type;  // 01
        std::uint16_t                    pad02; // 02
        Teaches                          teaches; // 04
    };
    static_assert(sizeof(OBJ_BOOK) == 0x08);

    class TESObjectBOOK : public TESBoundObject,
                          public TESFullName,
                          public TESModelTextureSwap,
                          public TESIcon,
                          public TESValueForm,
                          public TESWeightForm,
                          public TESDescription,
                          public BGSDestructibleObjectForm,
                          public BGSMessageIcon,
                          public BGSPickupPutdownSounds,
                          public BGSKeywordForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Book;
        enum ChangeFlags : std::uint32_t
        {
            kTeachesSkill = 1 << 5,
            kRead = 1 << 6
        };

        OBJ_BOOK       data;            // 94
        TESObjectSTAT* inventoryModel;  // 9C
        TESDescription itemCardDescription; // A0

        bool IsRead() const noexcept { return data.flags.any(OBJ_BOOK::Flag::kHasBeenRead); }
        bool TeachesSkill() const noexcept { return data.flags.any(OBJ_BOOK::Flag::kAdvancesActorValue); }
        bool TeachesSpell() const noexcept { return data.flags.any(OBJ_BOOK::Flag::kTeachesSpell); }
        SpellItem* GetSpell() const noexcept { return TeachesSpell() ? data.teaches.spell : nullptr; }
        bool CanBeTaken() const noexcept { return data.flags.none(OBJ_BOOK::Flag::kCantTake); }
        bool IsNote() const noexcept { return data.type == OBJ_BOOK::Type::kNoteScroll; }
    };
    static_assert(sizeof(TESObjectBOOK) == 0xAC);

    enum class TES_LIGHT_FLAGS : std::uint32_t
    {
        kNone = 0,
        kDynamic = 1 << 0,
        kCanCarry = 1 << 1,
        kNegative = 1 << 2,
        kFlicker = 1 << 3,
        kDeepCopy = 1 << 4,
        kOffByDefault = 1 << 5,
        kFlickerSlow = 1 << 6,
        kPulse = 1 << 7,
        kPulseSlow = 1 << 8,
        kSpotLight = 1 << 9,
        kSpotlight = 1 << 9,
        kSpotShadow = 1 << 10,
        kHemiShadow = 1 << 11,
        kOmniShadow = 1 << 12,
        kPortalStrict = 1 << 13
    };

    class TESObjectLIGH : public TESBoundAnimObject,
                          public TESFullName,
                          public TESModelTextureSwap,
                          public TESIcon,
                          public BGSMessageIcon,
                          public TESWeightForm,
                          public TESValueForm,
                          public BGSDestructibleObjectForm,
                          public BGSEquipType
    {
    public:
        static constexpr auto FORMTYPE = FormType::Light;
        struct OBJ_LIGH
        {
            std::int32_t                            time;               // 00
            std::uint32_t                           radius;             // 04
            Color                                   color;              // 08
            REX::EnumSet<TES_LIGHT_FLAGS, std::uint32_t> flags;         // 0C
            float                                   fallofExponent;     // 10
            float                                   fov;                // 14
            float                                   nearDistance;       // 18
            float                                   flickerPeriodRecip; // 1C
            float                                   flickerIntensityAmplitude; // 20
            float                                   flickerMovementAmplitude;  // 24
        } data;                    // 78
        float                   fade;   // A0
        BGSSoundDescriptorForm* sound;  // A4
        std::uint32_t           unkA8[3]; // A8

        bool CanBeCarried() const noexcept { return data.flags.any(TES_LIGHT_FLAGS::kCanCarry); }
    };
    static_assert(sizeof(TESObjectLIGH) == 0xB4);

    struct BGSHazardData
    {
        enum class BGSHazardFlags : std::uint32_t
        {
            kNone = 0,
            kPCOnly = 1 << 0,
            kInheritDuration = 1 << 1,
            kAlignToNormal = 1 << 2,
            kInheritRadius = 1 << 3,
            kDropToGround = 1 << 4,
            kTaperEffectivenessByProximity = 1 << 5
        };

        std::uint32_t                               limit;          // 00
        float                                       radius;         // 04
        float                                       lifetime;       // 08
        float                                       imageSpaceRadius; // 0C
        float                                       targetInterval; // 10
        REX::EnumSet<BGSHazardFlags, std::uint32_t> flags;          // 14
        SpellItem*                                  spell;          // 18
        TESObjectLIGH*                              light;          // 1C
        BGSImpactDataSet*                           impactDataSet;  // 20
        BGSSoundDescriptorForm*                     sound;          // 24
    };
    static_assert(sizeof(BGSHazardData) == 0x28);

    class BGSHazard : public TESBoundObject,
                      public TESFullName,
                      public TESModel,
                      public BGSPreloadable,
                      public TESImageSpaceModifiableForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Hazard;
        BGSHazardData data; // 48
    };
    static_assert(sizeof(BGSHazard) == 0x70);

    class BGSExplosion : public TESBoundObject,
                         public TESFullName,
                         public TESModel,
                         public TESEnchantableForm,
                         public BGSPreloadable,
                         public TESImageSpaceModifiableForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Explosion;
        std::uint32_t data[13]; // 58..8B (verified libSkyrim BGSExplosion.h sizeof 0x88)
    };
    static_assert(sizeof(BGSExplosion) == 0x88);

    class BGSProjectile : public TESBoundObject,
                          public TESFullName,
                          public TESModel,
                          public BGSPreloadable,
                          public BGSDestructibleObjectForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Projectile;
        struct BGSProjectileData
        {
            enum class Flag : std::uint16_t
            {
                kNone = 0,
                kHitScan = 1 << 0,
                kExplosion = 1 << 1,
                kExplosionAltTrigger = 1 << 2,
                kMuzzleFlash = 1 << 3,
                kCanTurnOff = 1 << 5,
                kCanPickUp = 1 << 6,
                kSupersonic = 1 << 7,
                kPinsLimbs = 1 << 8,
                kPassSMTransparent = 1 << 9,
                kDisableCombatAimCorrection = 1 << 10,
                kContinuousUpdate = 1 << 11
            };
            enum class Type : std::uint16_t
            {
                kMissile = 1,
                kLobber = 2,
                kBeam = 3,
                kFlame = 4,
                kCone = 5,
                kBarrier = 6,
                kArrow = 7
            };

            REX::EnumSet<Flag, std::uint16_t> flags;              // 00 (48)
            Type                              types;              // 02 (4A)
            float                             gravity;            // 04 (4C)
            float                             speed;              // 08 (50)
            float                             range;              // 0C (54)
            TESObjectLIGH*                    light;              // 10 (58)
            TESObjectLIGH*                    muzzleFlashLight;   // 14 (5C)
            float                             tracerChance;       // 18 (60)
            float                             explosionProximity; // 1C (64)
            float                             explosionTimer;     // 20 (68)
            BGSExplosion*                     explosionType;      // 24 (6C)
            BGSSoundDescriptorForm*           activeSoundLoop;    // 28 (70)
            float                             muzzleFlashDuration;// 2C (74)
            float                             fadeOutTime;        // 30 (78)
            float                             force;              // 34 (7C)
            BGSSoundDescriptorForm*           countdownSound;     // 38 (80)
            BGSSoundDescriptorForm*           deactivateSound;    // 3C (84)
            TESObjectWEAP*                    defaultWeaponSource;// 40 (88)
            float                             coneSpread;         // 44 (8C)
            float                             collisionRadius;    // 48 (90)
            float                             lifetime;           // 4C (94)
            float                             relaunchInterval;   // 50 (98)
            BGSTextureSet*                    decalData;          // 54 (9C)
            void*                             collisionLayer;     // 58 (A0)
        } data;                       // 48
        TESModel      muzzleFlashModel; // A4
        std::uint32_t soundLevel;       // B8

        bool IsArrow() const noexcept { return data.types == BGSProjectileData::Type::kArrow; }
        bool IsMissile() const noexcept { return data.types == BGSProjectileData::Type::kMissile; }
        bool IsGrenade() const noexcept { return data.types == BGSProjectileData::Type::kLobber; }
        bool IsBeam() const noexcept { return data.types == BGSProjectileData::Type::kBeam; }
        bool IsFlamethrower() const noexcept { return data.types == BGSProjectileData::Type::kFlame; }
        bool IsCone() const noexcept { return data.types == BGSProjectileData::Type::kCone; }
        bool IsBarrier() const noexcept { return data.types == BGSProjectileData::Type::kBarrier; }
    };
    static_assert(sizeof(BGSProjectile) == 0xBC);

    struct EffectShaderData
    {
        enum class Flags : std::uint32_t
        {
            kNone = 0,
            kNoMembraneShader = 1 << 0,
            kMembraneGreyscaleColor = 1 << 1,
            kMembraneGreyscaleAlpha = 1 << 2,
            kNoParticleShader = 1 << 3,
            kEdgeEffectInverse = 1 << 4,
            kAffectSkinOnly = 1 << 5,
            kSkinOnly = 1 << 5,
            kIgnoreAlpha = 1 << 6,
            kProjectUVs = 1 << 7,
            kIgnoreBaseGeometryAlpha = 1 << 8,
            kLighting = 1 << 9,
            kNoWeapons = 1 << 10,
            kParticleAnimated = 1 << 15,
            kParticleGreyscaleColor = 1 << 16,
            kParticleGreyscaleAlpha = 1 << 17,
            kUseBloodGeometry = 1 << 24
        };

        std::uint32_t unknown;                             // 00
        std::uint32_t membraneShaderSourceBlendMode;       // 04
        std::uint32_t membraneShaderBlendOperation;        // 08
        std::uint32_t membraneShaderZTestFunction;         // 0C
        Color         fillTextureEffectColorKey1;          // 10
        float         fillTextureEffectAlphaFadeInTime;    // 14
        float         fillTextureEffectFullAlphaTime;      // 18
        float         fillTextureEffectAlphaFadeOutTime;   // 1C
        float         fillTextureEffectPersistentAlphaRatio; // 20
        float         fillTextureEffectAlphaPulseAmplitude;// 24
        float         fillTextureEffectAlphaPulseFrequency;// 28
        float         fillTextureEffectTextureAnimationSpeedU; // 2C
        float         fillTextureEffectTextureAnimationSpeedV; // 30
        float         edgeEffectFallOff;                   // 34
        Color         edgeEffectColor;                     // 38
        float         edgeEffectAlphaFadeInTime;           // 3C
        float         edgeEffectFullAlphaTime;             // 40
        float         edgeEffectAlphaFadeOutTime;          // 44
        float         edgeEffectPersistentAlphaRatio;      // 48
        float         edgeEffectAlphaPulseAmplitude;       // 4C
        float         edgeEffectAlphaPulseFrequency;       // 50
        float         fillTextureEffectFullAlphaRatio;     // 54
        float         edgeEffectFullAlphaRatio;            // 58
        std::uint32_t membraneShaderDestBlendMode;         // 5C
        std::uint32_t particleShaderSourceBlendMode;       // 60
        std::uint32_t particleShaderBlendOperation;        // 64
        std::uint32_t particleShaderZTestOperation;        // 68
        std::uint32_t particleShaderDestBlendMode;         // 6C
        float         particleShaderParticleBirthRampUpTime; // 70
        float         particleShaderFullParticleBirthTime; // 74
        float         particleShaderParticleBirthRampDownTime; // 78
        float         particleShaderFullParticleBirthRatio;// 7C
        float         particleShaderPersistantParticleCount;// 80
        float         particleShaderParticleLifetime;      // 84
        float         particleShaderParticleLifetimeVariance; // 88
        float         particleShaderInitialSpeedAlongNormal; // 8C
        float         particleShaderAccelerationAlongNormal; // 90
        float         particleShaderInitialVelocity1;      // 94
        float         particleShaderInitialVelocity2;      // 98
        float         particleShaderInitialVelocity3;      // 9C
        float         particleShaderAcceleration1;         // A0
        float         particleShaderAcceleration2;         // A4
        float         particleShaderAcceleration3;         // A8
        float         particleShaderScaleKey1;             // AC
        float         particleShaderScaleKey2;             // B0
        float         particleShaderScaleKey1Time;         // B4
        float         particleShaderScaleKey2Time;         // B8
        Color         colorKey1;                           // BC
        Color         colorKey2;                           // C0
        Color         colorKey3;                           // C4
        float         colorKey1ColorAlpha;                 // C8
        float         colorKey2ColorAlpha;                 // CC
        float         colorKey3ColorAlpha;                 // D0
        float         colorKey1ColorKeyTime;               // D4
        float         colorKey2ColorKeyTime;               // D8
        float         colorKey3ColorKeyTime;               // DC
        float         particleShaderInitialSpeedAlongNormalVar; // E0
        float         particleShaderInitialRotation;       // E4
        float         particleShaderInitialRotationVar;    // E8
        float         particleShaderRotationSpeed;         // EC
        float         particleShaderRotationSpeedVar;      // F0
        BGSDebris*    addonModels;                         // F4
        float         holesStartTime;                      // F8
        float         holesEndTime;                        // FC
        float         holesStartVal;                       // 100
        float         holesEndVal;                         // 104
        float         edgeWidthAlphaUnits;                 // 108
        Color         edgeColor;                           // 10C
        float         explosionWindSpeed;                  // 110
        std::uint32_t textureCountU;                       // 114
        std::uint32_t textureCountV;                       // 118
        float         addonModelsFadeInTime;               // 11C
        float         addonModelsFadeOutTime;              // 120
        float         addonModelsScaleStart;               // 124
        float         addonModelsScaleEnd;                 // 128
        float         addonModelsScaleInTime;              // 12C
        float         addonModelsScaleOutTime;             // 130
        BGSSoundDescriptorForm* ambientSound;              // 134
        Color         fillTextureEffectColorKey2;          // 138
        Color         fillTextureEffectColorKey3;          // 13C
        float         fillTextureEffectColorKeyScaleTimeColorKey1Scale; // 140
        float         fillTextureEffectColorKeyScaleTimeColorKey2Scale; // 144
        float         fillTextureEffectColorKeyScaleTimeColorKey3Scale; // 148
        float         fillTextureEffectColorKeyScaleTimeColorKey1Time;  // 14C
        float         fillTextureEffectColorKeyScaleTimeColorKey2Time;  // 150
        float         fillTextureEffectColorKeyScaleTimeColorKey3Time;  // 154
        float         colorScale;                          // 158
        float         birthPositionOffset;                 // 15C
        float         birthPositionOffsetVariance;         // 160
        std::uint32_t particleShaderAnimatedStartFrame;    // 164
        std::uint32_t particleShaderAnimatedStartFrameVariance; // 168
        std::uint32_t particleShaderAnimatedEndFrame;      // 16C
        std::uint32_t particleShaderAnimatedLoopStartFrame;// 170
        std::uint32_t particleShaderAnimatedLoopStartVariance; // 174
        std::uint32_t particleShaderAnimatedFrameCount;    // 178
        std::uint32_t particleShaderAnimatedFrameCountVariance; // 17C
        REX::EnumSet<Flags, std::uint32_t> flags;          // 180
        float         fillTextureEffectTextureScaleU;      // 184
        float         fillTextureEffectTextureScaleV;      // 188
        std::uint32_t sceneGraphEmitDepthLimit;            // 18C
    };
    static_assert(sizeof(EffectShaderData) == 0x190);

    class TESEffectShader : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::EffectShader;
        EffectShaderData data;                 // 14
        TESTexture       fillTexture;          // 1A4
        TESTexture       particleShaderTexture;// 1AC
        TESTexture       holesTexture;         // 1B4
        TESTexture       membranePaletteTexture; // 1BC
        TESTexture       particlePaletteTexture; // 1C4
        void*            unk1CC;               // 1CC
        void*            unk1D0;               // 1D0
    };
    static_assert(sizeof(TESEffectShader) == 0x1D4);

    class TESFaction : public TESForm, public TESFullName, public TESReactionForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Faction;
        enum class FactionFlag : std::uint32_t
        {
            kNone = 0,
            kHiddenFromNPC = 1 << 0,
            kSpecialCombat = 1 << 1,
            kTrackCrime = 1 << 6,
            kIgnoresCrimes_Murder = 1 << 7,
            kIgnoresCrimes_Assult = 1 << 8,
            kIgnoresCrimes_Stealing = 1 << 9,
            kIngoresCrimes_Trespass = 1 << 10,
            kDoNotReportCrimesAgainstMembers = 1 << 11,
            kCrimeGold_UseDefaults = 1 << 12,
            kIgnoresCrimes_Pickpocket = 1 << 13,
            kVendor = 1 << 14,
            kCanBeOwner = 1 << 15,
            kIgnoresCrimes_Werewolf = 1 << 16
        };
        struct FACTION_CRIME_DATA
        {
            TESObjectREFR* jailMarker;           // 00 (34)
            TESObjectREFR* waitMarker;           // 04 (38)
            TESObjectREFR* stolenGoodsContainer; // 08 (3C)
            TESObjectREFR* playerInventoryContainer; // 0C (40)
            BGSListForm*   crimeGroup;           // 10 (44)
            BGSOutfit*     jailOutfit;           // 14 (48)
            bool           arrest;               // 18 (4C)
            bool           attackOnSight;        // 19 (4D)
            std::uint16_t  murderCrimeGold;      // 1A (4E)
            std::uint16_t  assaultCrimeGold;     // 1C (50)
            std::uint16_t  trespassCrimeGold;    // 1E (52)
            std::uint16_t  pickpocketCrimeGold;  // 20 (54)
            std::uint16_t  pad22;                // 22 (56)
            float          stealCrimeGoldMult;   // 24 (58)
            std::uint16_t  escapeCrimeGold;      // 28 (5C)
            std::uint16_t  werewolfCrimeGold;    // 2A (5E)
        };
        static_assert(sizeof(FACTION_CRIME_DATA) == 0x2C);

        struct FACTION_VENDOR_DATA
        {
            std::uint16_t  startHour;            // 00
            std::uint16_t  endHour;              // 02
            std::uint32_t  locationRadius;       // 04
            bool           buysStolen;           // 08
            bool           notBuySell;           // 09
            std::uint16_t  pad0A;                // 0A
            void*          vendorLocation;       // 0C
            TESCondition*  vendorConditions;     // 10
            BGSListForm*   vendorSellBuyList;    // 14
            TESObjectREFR* merchantContainer;    // 18
            std::uint32_t  lastDayReset;         // 1C
        };
        static_assert(sizeof(FACTION_VENDOR_DATA) == 0x20);

        BSSimpleList<void*>* crimeList;    // 2C
        REX::EnumSet<FactionFlag, std::uint32_t> dataFlags; // 30
        FACTION_CRIME_DATA   crimeData;    // 34
        FACTION_VENDOR_DATA  vendorData;   // 60
        BSSimpleList<void*>  rankData;     // 80
        std::int32_t         majorCrime;   // 88
        std::int32_t         minorCrime;   // 8C
        float                resistArrestTimeStamp; // 90
        float                pcEnemyFlagTimeStamp;  // 94

        bool IsVendor() const noexcept { return dataFlags.any(FactionFlag::kVendor); }
    };
    static_assert(sizeof(TESFaction) == 0x98);

    class TESObjectACTI : public TESBoundAnimObject,
                          public TESFullName,
                          public TESModelTextureSwap,
                          public BGSDestructibleObjectForm,
                          public BGSOpenCloseForm,
                          public BGSKeywordForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Activator;
        BGSSoundDescriptorForm* soundLoop;     // 5C
        BGSSoundDescriptorForm* soundActivate; // 60
        TESForm*                waterForm;     // 64
        std::uint16_t           flags;         // 68
        std::uint16_t           pad6A;         // 6A
    };
    static_assert(sizeof(TESObjectACTI) == 0x6C);

    class TESFurniture : public TESObjectACTI
    {
    public:
        static constexpr auto FORMTYPE = FormType::Furniture;
        enum class ActiveMarker : std::uint32_t
        {
            kNone = 0,
            kSit0 = 1 << 0,
            kSit1 = 1 << 1,
            kSit2 = 1 << 2,
            kSit3 = 1 << 3,
            kSit4 = 1 << 4,
            kSit5 = 1 << 5,
            kSit6 = 1 << 6,
            kSit7 = 1 << 7,
            kSit8 = 1 << 8,
            kSit9 = 1 << 9,
            kSit10 = 1 << 10,
            kSit11 = 1 << 11,
            kSit12 = 1 << 12,
            kSit13 = 1 << 13,
            kSit14 = 1 << 14,
            kSit15 = 1 << 15,
            kSit16 = 1 << 16,
            kSit17 = 1 << 17,
            kSit18 = 1 << 18,
            kSit19 = 1 << 19,
            kSit20 = 1 << 20,
            kSit21 = 1 << 21,
            kSit22 = 1 << 22,
            kSit23 = 1 << 23,
            kDisablesActivation = 1 << 25,
            kIsPerch = 1 << 26,
            kMustExitToTalk = 1 << 27,
            kCanLean = 1 << 29,
            kCanSit = 1 << 30,
            kCanSleep = 1u << 31
        };
        struct WorkBenchData
        {
            std::uint8_t benchType; // 00
            std::uint8_t usesSkill; // 01
            std::uint16_t pad02;    // 02
        };

        BSTArray<void*>                              entryPointDataArray; // 6C
        WorkBenchData                                workBenchData;       // 78
        REX::EnumSet<ActiveMarker, std::uint32_t>    furnFlags;           // 7C
        SpellItem*                                   associatedForm;      // 80
    };
    static_assert(sizeof(TESFurniture) == 0x84);

    class TESIdleForm : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Idle;
        TESCondition   conditions;       // 14
        std::uint8_t   loopMin;          // 18
        std::uint8_t   loopMax;          // 19
        std::uint8_t   flags;            // 1A
        std::uint8_t   animationGroupSelection; // 1B
        std::uint16_t  replayDelay;      // 1C
        std::uint16_t  pad1E;            // 1E
        void*          childIdles;       // 20
        TESIdleForm*   parentIdle;       // 24
        TESIdleForm*   prevIdle;         // 28
        BSFixedString  animFileName;     // 2C
        BSFixedString  animEventName;    // 30
        BSString       formEditorID;     // 34
    };
    static_assert(sizeof(TESIdleForm) == 0x3C);

    enum class PACKAGE_PROCEDURE_TYPE : std::uint8_t
    {
        kNone = 0
    };

    struct PACKAGE_DATA
    {
        std::uint32_t                                 packFlags; // 00 (14)
        REX::TEnum<PACKAGE_PROCEDURE_TYPE, std::uint8_t> packType; // 04 (18)
        std::uint8_t                                  interruptOverrideType; // 05 (19)
        std::uint8_t                                  preferredSpeed; // 06 (1A)
        std::uint8_t                                  pad07; // 07 (1B)
        std::uint16_t                                 foBehaviorFlags; // 08 (1C)
        std::uint16_t                                 packageSpecificFlags; // 0A (1E)
    };
    static_assert(sizeof(PACKAGE_DATA) == 0x0C);

    class TESPackage : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Package;
        PACKAGE_DATA       packData;       // 14
        void*              unk20;          // 20 (TESPackageData*)
        void*              unk24;          // 24 (PackageLocation*)
        void*              unk28;          // 28 (PackageTarget*)
        BGSIdleCollection* idleCollection; // 2C (verified classic-re TESPackage.h:346)
        std::uint32_t      unk30[3];       // 30 (Schedule)
        TESCondition       packConditions; // 3C
        void*              unk40;          // 40 (combatStyle)
        TESQuest*          owningQuest;    // 44
        std::uint32_t      unk48[14];      // 48
    };
    static_assert(offsetof(TESPackage, idleCollection) == 0x2C);
    static_assert(offsetof(TESPackage, packConditions) == 0x3C);
    static_assert(sizeof(TESPackage) == 0x80);

    class TESTopicInfo : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Info;
        TESTopic*     parentTopic;     // 14
        TESTopicInfo* dataInfo;        // 18
        TESCondition  objConditions;   // 1C
        std::uint16_t infoIndex;       // 20
        bool          saidOnce;        // 22
        std::uint8_t  favorLevel;      // 23
        std::uint16_t responseFlags;   // 24
        std::uint16_t hoursUntilReset; // 26
        std::uint32_t fileOffset;      // 28
    };
    static_assert(sizeof(TESTopicInfo) == 0x2C);

    class BGSCameraPath : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::CameraPath;
        TESCondition  conditions; // 14
        std::uint32_t unk18[6];   // 18
    };
    static_assert(sizeof(BGSCameraPath) == 0x30);

    class BGSConstructibleObject : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::ConstructibleObject;
        TESContainer  requiredItems;  // 14
        TESCondition  conditions;     // 20
        TESForm*      createdItem;    // 24
        BGSKeyword*   benchKeyword;   // 28
        std::uint16_t createdCount;   // 2C
        std::uint16_t pad2E;          // 2E
    };
    static_assert(sizeof(BGSConstructibleObject) == 0x30);

    class TESLoadScreen : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::LoadScreen;
        TESCondition  conditions;  // 14
        void*         loadNIF;     // 18
        BSFixedString loadingText; // 1C
    };
    static_assert(sizeof(TESLoadScreen) == 0x20);

    class TESKey : public TESBoundObject,
                   public TESFullName,
                   public TESModelTextureSwap,
                   public TESIcon,
                   public TESValueForm,
                   public TESWeightForm,
                   public BGSDestructibleObjectForm,
                   public BGSMessageIcon,
                   public BGSPickupPutdownSounds,
                   public BGSKeywordForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::KeyMaster;
    };

    class TESLevItem : public TESBoundObject, public TESLeveledList
    {
    public:
        static constexpr auto FORMTYPE = FormType::LeveledItem;
    };
    static_assert(sizeof(TESLevItem) == 0x34);

    class TESLevCharacter : public TESBoundAnimObject, public TESLeveledList, public TESModelTextureSwap
    {
    public:
        static constexpr auto FORMTYPE = FormType::LeveledNPC;
    };
    static_assert(sizeof(TESLevCharacter) == 0x50);

    class TESLevSpell : public TESBoundObject, public TESLeveledList
    {
    public:
        static constexpr auto FORMTYPE = FormType::LeveledSpell;
    };
    static_assert(sizeof(TESLevSpell) == 0x34);

    class TESShout : public TESForm,
                     public TESFullName,
                     public BGSMenuDisplayObject,
                     public BGSEquipType,
                     public TESDescription
    {
    public:
        static constexpr auto FORMTYPE = FormType::Shout;
        struct Variation
        {
            TESWordOfPower* word;         // 00
            SpellItem*      spell;        // 04
            float           recoveryTime; // 08
        };
        Variation variations[3]; // 38
    };
    static_assert(sizeof(TESShout) == 0x5C);

    class TESImageSpaceModifier : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::ImageAdapter;
        std::uint8_t pad14[0x72C - 0x14];
    };
    static_assert(sizeof(TESImageSpaceModifier) == 0x72C);

    class BGSHeadPart : public TESForm, public TESFullName, public TESModelTextureSwap
    {
    public:
        static constexpr auto FORMTYPE = FormType::HeadPart;
        enum class HeadPartType : std::uint32_t
        {
            kMisc = 0,
            kFace = 1,
            kEyes = 2,
            kHair = 3,
            kFacialHair = 4,
            kScar = 5,
            kEyebrows = 6,
            kTotal = 7
        };
        enum class Flag : std::uint8_t
        {
            kNone = 0,
            kPlayable = 1 << 0,
            kMale = 1 << 1,
            kFemale = 1 << 2,
            kIsExtraPart = 1 << 3,
            kUseSolidTint = 1 << 4
        };

        REX::EnumSet<Flag, std::uint8_t> flags;        // 38
        std::uint8_t                     pad39[3];     // 39
        HeadPartType                     type;         // 3C
        BSTArray<BGSHeadPart*>           extraParts;   // 40
        BGSTextureSet*                   textureSet;   // 4C
        TESModelTri                      morphs[3];    // 50
        BGSColorForm*                    color;        // 8C
        BGSListForm*                     validRaces;   // 90
        BSFixedString                    formEditorID; // 94

        bool IsExtraPart() const noexcept { return flags.any(Flag::kIsExtraPart); }
    };
    static_assert(sizeof(BGSHeadPart) == 0x98);

    class TESRace : public TESForm,
                    public TESFullName,
                    public TESDescription,
                    public TESSpellList,
                    public BGSSkinForm,
                    public BGSBipedObjectForm,
                    public BGSKeywordForm,
                    public BGSAttackDataForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Race;
        enum class Flag : std::uint32_t
        {
            kNone = 0,
            kPlayable = 1u << 0,
            kFaceGenHead = 1u << 1,
            kChild = 1u << 2,
            kTiltFrontBack = 1u << 3,
            kTiltLeftRight = 1u << 4,
            kNoShadow = 1u << 5,
            kSwims = 1u << 6,
            kFlies = 1u << 7,
            kWalks = 1u << 8,
            kImmobile = 1u << 9,
            kNotPushable = 1u << 10,
            kNoCombatInWater = 1u << 11,
            kNoRotatingToHeadTrack = 1u << 12,
            kUseHeadTrackAnims = 1u << 15,
            kSpellsAlignWithMagicNode = 1u << 16,
            kUseWorldRaycastsForFootIK = 1u << 17,
            kAllowRagdollCollision = 1u << 18,
            kCantOpenDoors = 1u << 20,
            kAllowPCDialogue = 1u << 21,
            kNoKnockdowns = 1u << 22,
            kAllowPickpocket = 1u << 23,
            kAlwaysUseProxyController = 1u << 24,
            kOverlayHeadPartList = 1u << 26,
            kOverrideHeadPartList = 1u << 27,
            kAllowMultipleMembraneShaders = 1u << 29,
            kCanDualWield = 1u << 30,
            kAvoidsRoads = 1u << 31
        };

        struct RACE_DATA
        {
            std::uint8_t                    skillBoosts[14]; // 00
            std::uint16_t                   pad0E;           // 0E
            float                           height[2];       // 10
            float                           weight[2];       // 18
            REX::EnumSet<Flag, std::uint32_t> flags;         // 20
            float                           startingHealth;  // 24
            float                           startingMagicka; // 28
            float                           startingStamina; // 2C
            float                           baseCarryWeight; // 30
            float                           baseMass;        // 34
            float                           accelerate;      // 38
            float                           decelerate;      // 3C
            std::uint32_t                   raceSize;        // 40
            std::int32_t                    headObject;      // 44
            std::int32_t                    hairObject;      // 48
            std::uint32_t                   unk4C;           // 4C
            float                           injuredHealthPercent; // 50
            float                           healthRegen;     // 54
            float                           magickaRegen;    // 58
            float                           staminaRegen;    // 5C
            float                           unarmedDamage;   // 60
            float                           unarmedReach;    // 64
            std::int32_t                    bodyObject;      // 68
            float                           aimAngleTolerance; // 6C
            float                           flightRadius;    // 70
            float                           angleAccelerate; // 74
            float                           angleTolerance;  // 78
            std::uint32_t                   flags2;          // 7C
            std::uint32_t                   unk80;           // 80
            std::uint32_t                   unk84;           // 84
            NiPoint3                        mountOffset;     // 88
            NiPoint3                        dismountOffset;  // 94
            NiPoint3                        mountCameraOffset; // A0
        };
        static_assert(sizeof(RACE_DATA) == 0xAC);

        struct FaceRelatedData
        {
            std::uint8_t               pad00[0x90];
            BSTArray<void*>*           tintMasks;               // 90
            BSTArray<BGSTextureSet*>*  faceDetailsTextureSets;  // 94
            BGSTextureSet*             defaultFaceDetailsTextureSet; // 98
            BSTArray<TESNPC*>*         presetNPCs;              // 9C
            BSTArray<BGSColorForm*>*   availableHairColors;     // A0
            BGSColorForm*              defaultHairColor;        // A4
            BSTArray<BGSHeadPart*>*    headParts;               // A8
        };

        TESModel                  skeletonModels[2];       // 058
        RACE_DATA                 data;                    // 080
        BGSTextureModel           bodyTextureModels[2];    // 12C
        BGSBehaviorGraphModel     behaviorGraphs[2];       // 154
        BSFixedString             rootBehaviorGraphNames[2]; // 17C
        BSFixedString             rootBehaviorGraphPaths[2]; // 184
        BGSVoiceType*             defaultVoiceTypes[2];    // 18C
        BGSBodyPartData*          bodyPartData;            // 194
        TESObjectARMO*            decapitateArmor[2];      // 198
        BSTArray<void*>           unk1A0[2];               // 1A0
        void*                     unk1B8[4];               // 1B8
        void*                     attackAnimationArrayMap[2]; // 1C8 (4+4=8? wait 1C8 is 1 ptr per sex = 8 bytes -> 1D0)
        BSFixedString             formEditorID;            // 1D0 (verify: 1C8+8=1D0; libSkyrim had 1CC because 1 ptr, keep layout safe)
        std::uint8_t              pad1D4[0x2B4 - 0x1D4];
        FaceRelatedData*          faceRelatedData[2];      // 2B4

        bool AllowsPCDialogue() const noexcept { return data.flags.any(Flag::kAllowPCDialogue); }
        bool AllowsPickpocket() const noexcept { return data.flags.any(Flag::kAllowPickpocket); }
    };
    static_assert(sizeof(TESRace) == 0x2BC);

    // =========================================================================
    // TESActorBase & TESNPC (verified 32-bit LE ABI, size 0x164)
    // =========================================================================
    class TESActorBase : public TESBoundAnimObject,
                         public TESActorBaseData,
                         public TESContainer,
                         public TESSpellList,
                         public TESAIForm,
                         public TESFullName,
                         public ActorValueOwner,
                         public BGSDestructibleObjectForm,
                         public BGSSkinForm,
                         public BGSKeywordForm,
                         public BGSAttackDataForm,
                         public BGSPerkRankArray
    {
    public:
        virtual bool            GetHasPLSpecOffset() const { return false; }
        virtual TESCombatStyle* GetCombatStyle() { return nullptr; }
        virtual void            SetCombatStyle(TESCombatStyle*) {}
        virtual TESForm*        GetAsForm() { return this; }
    };
    static_assert(sizeof(TESActorBase) == 0xC0);

    class TESNPC : public TESActorBase,
                   public TESRaceForm,
                   public BGSOverridePackCollection,
                   public BSTEventSink<MenuOpenCloseEvent>
    {
    public:
        static constexpr auto FORMTYPE = FormType::NPC;
        enum ChangeFlags : std::uint32_t
        {
            kBaseData = 1 << 1,
            kAttributes = 1 << 2,
            kAIData = 1 << 3,
            kSpellList = 1 << 4,
            kFullName = 1 << 5,
            kFactions = 1 << 6,
            kFace = 1 << 11,
            kGender = 1 << 24,
            kRace = 1 << 25
        };

        struct HeadRelatedData
        {
            BGSColorForm*  hairColor;       // 00
            BGSTextureSet* faceDetails;     // 04
        };

        struct FaceData
        {
            float         morphs[19];
            std::int32_t  parts[4];
        };

        std::uint8_t    skills[18];         // 0E0
        std::uint8_t    skillOffsets[18];   // 0F2
        std::uint16_t   health;             // 104
        std::uint16_t   magicka;            // 106
        std::uint16_t   stamina;            // 108
        std::uint16_t   pad10A;             // 10A
        TESClass*       npcClass;           // 10C
        HeadRelatedData* headRelatedData;   // 110
        BGSListForm*    giftFilter;         // 114
        TESCombatStyle* combatStyle;        // 118
        TESLevItem*     deathItem;          // 11C
        TESRace*        originalRace;       // 120
        TESNPC*         faceNPC;            // 124
        float           height;             // 128
        float           weight;             // 12C
        std::uint32_t   sounds;             // 130
        BSFixedString   shortName;          // 134
        TESObjectARMO*  farSkin;            // 138
        BGSOutfit*      defaultOutfit;      // 13C
        BGSOutfit*      sleepOutfit;        // 140
        BGSListForm*    defaultPackList;    // 144
        TESFaction*     crimeFaction;       // 148
        BGSHeadPart**   headParts;          // 14C
        std::int8_t     numHeadParts;       // 150
        std::uint8_t    soundLevel;         // 151
        std::uint8_t    unk152;             // 152
        std::uint8_t    unk153;             // 153
        Color           bodyTintColor;      // 154
        BSTArray<BGSRelationship*>* relationships; // 158
        FaceData*       faceData;           // 15C
        void*           tintLayers;         // 160

        SEX GetSex() const noexcept
        {
#ifdef PO3_PE_UNIT_TESTS
            return actorFlags.any(TESActorBaseData::Flag::kFemale) ? SEX::kFemale : SEX::kMale;
#else
            using fn_t = char(__thiscall*)(const TESNPC*);
            return static_cast<SEX>(reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESNPC_GetSex))(this));
#endif
        }

        bool IsFemale() const noexcept { return GetSex() == SEX::kFemale; }

        TESNPC* GetRootTemplate() noexcept
        {
            TESNPC* cur = this;
            for (int depth = 0; depth < 32 && cur && cur->baseTemplateForm; ++depth) {
                if (auto* next = cur->baseTemplateForm->As<TESNPC>()) {
                    cur = next;
                } else {
                    break;
                }
            }
            return cur;
        }

        TESSpellList* GetSpellList() noexcept { return static_cast<TESSpellList*>(this); }
        const TESSpellList* GetSpellList() const noexcept { return static_cast<const TESSpellList*>(this); }
        bool AffectsStealthMeter() const noexcept { return actorFlags.none(TESActorBaseData::Flag::kDoesntAffectStealthMeter); }

        const char* GetShortName() const noexcept
        {
            return !shortName.empty() ? shortName.c_str() : GetFullName();
        }

        TESObjectARMO* GetSkin() const noexcept
        {
            if (skin) {
                return skin;
            }
            return race ? race->skin : nullptr;
        }

        BGSColorForm* GetHairColor() const noexcept
        {
            return headRelatedData ? headRelatedData->hairColor : nullptr;
        }

        BGSTextureSet* GetFaceTextureSet() const noexcept
        {
            return headRelatedData ? headRelatedData->faceDetails : nullptr;
        }

        BGSHeadPart* GetCurrentHeadPartByType(BGSHeadPart::HeadPartType a_type) const noexcept
        {
            if (headParts) {
                for (std::int8_t i = 0; i < numHeadParts; ++i) {
                    if (headParts[i] && headParts[i]->type == a_type) {
                        return headParts[i];
                    }
                }
            }
            return nullptr;
        }

        void ChangeHeadPart(BGSHeadPart* a_target) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(TESNPC*, BGSHeadPart*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESNPC_ChangeHeadPart))(this, a_target);
#else
            (void)a_target;
#endif
        }

        void UpdateNeck(BSFaceGenNiNode* a_faceNode) noexcept
        {
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = void(__thiscall*)(TESNPC*, BSFaceGenNiNode*);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESNPC_UpdateNeck))(this, a_faceNode);
#else
            (void)a_faceNode;
#endif
        }

        bool IsPlayer() const noexcept { return formID == 0x07; }
    };
    static_assert(sizeof(TESNPC) == 0x164);

    // =========================================================================
    // TESWeather & TESRegion (verified 32-bit LE ABI)
    // =========================================================================
    class TESWeather : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Weather;
        enum class WeatherDataFlag : std::uint8_t
        {
            kNone = 0,
            kPleasant = 1 << 0,
            kCloudy = 1 << 1,
            kRainy = 1 << 2,
            kSnow = 1 << 3,
            kPermAurora = 1 << 4,
            kAuroraFollowsSun = 1 << 5
        };

        struct Data
        {
            std::int8_t  windSpeed;                  // 00
            std::int8_t  unk01;                      // 01
            std::int8_t  unk02;                      // 02
            std::int8_t  transDelta;                 // 03
            std::int8_t  sunGlare;                   // 04
            std::int8_t  sunDamage;                  // 05
            std::int8_t  precipitationBeginFadeIn;   // 06
            std::int8_t  precipitationEndFadeOut;    // 07
            std::int8_t  thunderLightningBeginFadeIn;// 08
            std::int8_t  thunderLightningEndFadeOut; // 09
            std::int8_t  thunderLightningFrequency;  // 0A
            struct Color3
            {
                std::uint8_t red;
                std::uint8_t green;
                std::uint8_t blue;
            };
            REX::EnumSet<WeatherDataFlag, std::uint8_t> flags; // 0B
            Color3       lightningColor;             // 0C (3 bytes: R, G, B)
            std::int8_t  visualEffectBegin;          // 0F
            std::int8_t  visualEffectEnd;            // 10
            std::int8_t  windDirection;              // 11
            std::int8_t  windDirectionRange;         // 12
            std::uint8_t pad13;                      // 13
        };
        static_assert(sizeof(Data) == 0x14);

        struct FogData
        {
            float dayNear;
            float dayFar;
            float nightNear;
            float nightFar;
            float dayPow;
            float nightPow;
            float dayMax;
            float nightMax;
        };

        TESTexture1024 cloudTextures[32];             // 014
        std::int8_t    cloudLayerSpeedY[32];          // 114
        std::int8_t    cloudLayerSpeedX[32];          // 134
        Color          cloudColorData[32][4];         // 154
        float          cloudAlpha[32][4];             // 354
        std::uint32_t  cloudLayerDisabledBits;        // 554
        Data           data;                          // 558
        FogData        fogData;                       // 56C
        Color          colorData[17][4];              // 58C
        BSSimpleList<void*> sounds;                   // 69C
        BSTArray<void*> skyStatics;                   // 6A4
        std::uint32_t  numCloudLayers;                // 6B0
        TESImageSpace* imageSpaces[4];                // 6B4
        BGSLightingTemplate::DirectionalAmbientLightingColors directionalAmbientLightingColors[4]; // 6C4
        TESModel       aurora;                        // 744
        BGSShaderParticleGeometryData* precipitationData; // 758
        BGSReferenceEffect* referenceEffect;          // 75C
    };
    static_assert(sizeof(TESWeather) == 0x760);

    class TESRegion : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Region;
        void*             dataList;       // 14
        void*             pointLists;     // 18
        void*             worldSpace;     // 1C
        TESWeather*       currentWeather; // 20
        NiColor           emittanceColor; // 24
    };

    // =========================================================================
    // Quests, Aliases, Scenes (verified 32-bit LE ABI)
    // =========================================================================
    class BGSBaseAlias
    {
    public:
        static constexpr VMTypeID VMTYPEID = 136; // Verified TESV 1.9.32 kFormType_Alias = 0x88

        enum class FLAGS : std::uint32_t
        {
            kNone = 0,
            kReserves = 1 << 0,
            kOptional = 1 << 1,
            kQuestObject = 1 << 2,
            kAllowReuse = 1 << 3,
            kAllowDead = 1 << 4,
            kLoadedOnly = 1 << 5,
            kEssential = 1 << 6,
            kAllowDisabled = 1 << 7,
            kStoreName = 1 << 8,
            kAllowReserved = 1 << 9,
            kProtected = 1 << 10,
            kNoFillType = 1 << 11,
            kAllowDestroyed = 1 << 12,
            kClosest = 1 << 13,
            kUsesStoredText = 1 << 14,
            kInitiallyDisabled = 1 << 15,
            kAllowCleared = 1 << 16,
            kClearsNameWhenRemoved = 1 << 17
        };

        enum class FILL_TYPE : std::uint16_t
        {
            kConditions = 0,
            kForced = 1,
            kFromAlias = 2,
            kFromEvent = 3,
            kCreated = 4,
            kFromExternal = 5,
            kUniqueActor = 6,
            kNearAlias = 7
        };

        virtual ~BGSBaseAlias() = default;
        virtual bool                  Load(TESFile*) = 0;
        virtual void                  InitItem(TESForm*) = 0;
        virtual const BSFixedString&  QType() const = 0;

        BSFixedString                      aliasName;   // 04
        TESQuest*                          owningQuest; // 08
        std::uint32_t                      aliasID;     // 0C
        REX::EnumSet<FLAGS, std::uint32_t> flags;       // 10
        REX::TEnum<FILL_TYPE, std::uint16_t> fillType;  // 14
        std::uint16_t                      pad16;       // 16

        bool IsQuestObject() const noexcept { return flags.any(FLAGS::kQuestObject); }
        bool IsEssential() const noexcept { return flags.any(FLAGS::kEssential); }
        bool IsProtected() const noexcept { return flags.any(FLAGS::kProtected); }
        VMTypeID GetVMTypeID() const noexcept { return VMTYPEID; }
    };
    static_assert(sizeof(BGSBaseAlias) == 0x18);

    class BGSRefAlias : public BGSBaseAlias
    {
    public:
        static constexpr VMTypeID VMTYPEID = 137; // Verified TESV 1.9.32 kFormType_ReferenceAlias = 0x89

        virtual void Unk_04() {}

        union FillData
        {
            std::uint32_t raw[3];
            struct
            {
                ObjectRefHandle forcedRef;
            } forced;
            struct
            {
                TESNPC* uniqueActor;
            } uniqueActor;
        } fillData;                // 18
        TESCondition* conditions;  // 24

        TESObjectREFR* GetReference() const noexcept;
        Actor*         GetActorReference() const noexcept;
    };
    static_assert(sizeof(BGSRefAlias) == 0x28);

    struct QUEST_DATA
    {
        enum class Flag : std::uint16_t
        {
            kNone = 0,
            kEnabled = 1 << 0,
            kCompleted = 1 << 1,
            kAddIdleToHello = 1 << 2,
            kAllowRepeatStages = 1 << 3,
            kStartsEnabled = 1 << 4,
            kDisplayedInHUD = 1 << 5,
            kFailed = 1 << 6,
            kStageWait = 1 << 7,
            kRunOnce = 1 << 8,
            kExcludeFromExport = 1 << 9,
            kWarnOnAliasFillFailure = 1 << 10,
            kActive = 1 << 11,
            kRepeatsConditions = 1 << 12,
            kKeepInstance = 1 << 13,
            kWantDormant = 1 << 14,
            kHasDialogueData = 1 << 15
        };
        enum class Type : std::uint8_t
        {
            kNone = 0,
            kMainQuest = 1,
            kMagesGuild = 2,
            kThievesGuild = 3,
            kDarkBrotherhood = 4,
            kCompanionsQuest = 5,
            kMiscellaneous = 6,
            kDaedric = 7,
            kSideQuest = 8,
            kCivilWar = 9,
            kDLC01_Vampire = 10,
            kDLC02_Dragonborn = 11
        };

        float                             questDelayTime; // 00
        REX::EnumSet<Flag, std::uint16_t> flags;          // 04
        std::int8_t                       priority;       // 06
        Type                              questType;      // 07
    };
    static_assert(sizeof(QUEST_DATA) == 0x08);

    struct BGSQuestObjective
    {
        BSFixedString displayText; // 00
        TESQuest*     ownerQuest;  // 04
        void*         targets;     // 08
        std::uint32_t numTargets;  // 0C
        std::uint16_t index;       // 10
        bool          initialized; // 12
        std::uint8_t  state;       // 13
        std::uint32_t unk14;       // 14
    };
    static_assert(sizeof(BGSQuestObjective) == 0x18);

    struct TESQuestStage
    {
        struct Data
        {
            std::uint16_t index; // 00
            std::uint8_t  flags; // 02
            std::uint8_t  pad03; // 03
        } data;
    };
    static_assert(sizeof(TESQuestStage) == 0x04);

    class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
    {
    public:
        static constexpr auto FORMTYPE = FormType::Quest;

        BSTArray<void*>            instanceData;       // 020
        std::uint32_t              currentInstanceID;  // 02C
        BSTArray<BGSBaseAlias*>    aliases;            // 030
        std::uint8_t               refAliasMap[0x20];  // 03C (BSTHashMap<uint32_t, RefHandle>)
        std::uint8_t               locAliasMap[0x20];  // 05C
        QUEST_DATA                 data;               // 07C
        std::int32_t               eventID;            // 084
        BSTArray<TESQuestStage>*   executedStages;     // 088
        BSSimpleList<TESQuestStage*>* waitingStages;   // 08C
        BSSimpleList<BGSQuestObjective*> objectives;   // 090
        TESCondition               objConditions;      // 098
        TESCondition               storyManagerConditions; // 09C
        std::uint8_t               topicMap[0x20];     // 0A0
        std::uint8_t               unk0C0[0x20];       // 0C0
        BSTArray<void*>            unk0E0[6];          // 0E0
        BSTArray<void*>            unk128;             // 128
        BSTArray<TESGlobal*>*      textGlobals;        // 134
        std::uint16_t              currentStage;       // 138
        bool                       alreadyRun;         // 13A
        std::uint8_t               pad13B;             // 13B
        BSString                   formEditorID;       // 13C
        void*                      startEventData;     // 144
        void*                      unk148;             // 148
        BSTArray<RefHandle>        unk14C;             // 14C

        bool IsRunning() const noexcept { return data.flags.any(QUEST_DATA::Flag::kEnabled) && !data.flags.any(QUEST_DATA::Flag::kStageWait); }
        bool IsCompleted() const noexcept { return data.flags.any(QUEST_DATA::Flag::kCompleted); }
        bool IsActive() const noexcept { return data.flags.any(QUEST_DATA::Flag::kActive); }
        std::uint16_t GetCurrentStageID() const noexcept { return currentStage; }
        QUEST_DATA::Type GetType() const noexcept { return data.questType; }

        ObjectRefHandle GetAliasedRef(std::uint32_t a_aliasID) const noexcept
        {
            ObjectRefHandle out{};
#ifndef PO3_PE_UNIT_TESTS
            using fn_t = RefHandle&(__thiscall*)(const TESQuest*, RefHandle&, std::uint32_t);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESQuest_GetAliasedRef))(this, out.native_handle, a_aliasID);
#else
            (void)a_aliasID;
#endif
            return out;
        }
    };
    static_assert(sizeof(TESQuest) == 0x158);

    class BGSScene : public TESForm
    {
    public:
        static constexpr auto FORMTYPE = FormType::Scene;
        BSTArray<void*> phases;       // 14
        BSTArray<std::uint32_t> actors; // 20
        BSTArray<std::uint32_t> actorFlags; // 2C
        BSTArray<std::uint32_t> actorProgressionFlags; // 38
        BSTArray<void*> actions;      // 44
        TESQuest*       parentQuest;  // 50
        std::uint32_t   flags;        // 54
        TESCondition    conditions;   // 58
        bool            isPlaying;    // 5C
        std::uint8_t    pad5D[19];    // 5D
    };
    static_assert(sizeof(BGSScene) == 0x70);

    // =========================================================================
    // RTTI Trait Specializations for Forms & Components
    // =========================================================================
    template <> struct RTTITrait<TESForm>                   { static constexpr std::uintptr_t value = LEAddr::RTTI_TESForm; };
    template <> struct RTTITrait<TESFullName>               { static constexpr std::uintptr_t value = LEAddr::RTTI_TESFullName; };
    template <> struct RTTITrait<BGSKeywordForm>            { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSKeywordForm; };
    template <> struct RTTITrait<TESModelTextureSwap>       { static constexpr std::uintptr_t value = LEAddr::RTTI_TESModelTextureSwap; };
    template <> struct RTTITrait<TESModel>                  { static constexpr std::uintptr_t value = LEAddr::RTTI_TESModel; };
    template <> struct RTTITrait<TESIcon>                   { static constexpr std::uintptr_t value = LEAddr::RTTI_TESIcon; };
    template <> struct RTTITrait<TESTexture>                { static constexpr std::uintptr_t value = LEAddr::RTTI_TESTexture; };
    template <> struct RTTITrait<BGSMessageIcon>            { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSMessageIcon; };
    template <> struct RTTITrait<TESWeightForm>             { static constexpr std::uintptr_t value = LEAddr::RTTI_TESWeightForm; };
    template <> struct RTTITrait<BGSEquipType>              { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSEquipType; };
    template <> struct RTTITrait<BGSDestructibleObjectForm> { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSDestructibleObjectForm; };
    template <> struct RTTITrait<BGSPickupPutdownSounds>    { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSPickupPutdownSounds; };
    template <> struct RTTITrait<TESEnchantableForm>        { static constexpr std::uintptr_t value = LEAddr::RTTI_TESEnchantableForm; };
    template <> struct RTTITrait<TESValueForm>              { static constexpr std::uintptr_t value = LEAddr::RTTI_TESValueForm; };
    template <> struct RTTITrait<TESDescription>            { static constexpr std::uintptr_t value = LEAddr::RTTI_TESDescription; };
    template <> struct RTTITrait<TESBipedModelForm>         { static constexpr std::uintptr_t value = LEAddr::RTTI_TESBipedModelForm; };
    template <> struct RTTITrait<BGSBipedObjectForm>        { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSBipedObjectForm; };
    template <> struct RTTITrait<BGSPerkRankArray>          { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSPerkRankArray; };
    template <> struct RTTITrait<TESLeveledList>            { static constexpr std::uintptr_t value = LEAddr::RTTI_TESLeveledList; };
    template <> struct RTTITrait<TESContainer>              { static constexpr std::uintptr_t value = LEAddr::RTTI_TESContainer; };
    template <> struct RTTITrait<TESAttackDamageForm>       { static constexpr std::uintptr_t value = LEAddr::RTTI_TESAttackDamageForm; };
    template <> struct RTTITrait<BGSKeyword>                { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSKeyword; };
    template <> struct RTTITrait<BGSColorForm>              { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSColorForm; };
    template <> struct RTTITrait<TESGlobal>                 { static constexpr std::uintptr_t value = LEAddr::RTTI_TESGlobal; };
    template <> struct RTTITrait<BGSListForm>               { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSListForm; };
    template <> struct RTTITrait<BGSArtObject>              { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSArtObject; };
    template <> struct RTTITrait<BGSReferenceEffect>        { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSReferenceEffect; };
    template <> struct RTTITrait<BGSAssociationType>        { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSAssociationType; };
    template <> struct RTTITrait<BGSDebris>                 { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSDebris; };
    template <> struct RTTITrait<BGSFootstepSet>            { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSFootstepSet; };
    template <> struct RTTITrait<BGSImpactDataSet>          { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSImpactDataSet; };
    template <> struct RTTITrait<BGSLightingTemplate>       { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSLightingTemplate; };
    template <> struct RTTITrait<BGSMaterialObject>         { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSMaterialObject; };
    template <> struct RTTITrait<BGSMessage>                { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSMessage; };
    template <> struct RTTITrait<BGSSoundDescriptorForm>    { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSSoundDescriptorForm; };
    template <> struct RTTITrait<BGSLocation>               { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSLocation; };
    template <> struct RTTITrait<BGSPerk>                   { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSPerk; };
    template <> struct RTTITrait<TESAmmo>                   { static constexpr std::uintptr_t value = LEAddr::RTTI_TESAmmo; };
    template <> struct RTTITrait<TESObjectARMA>             { static constexpr std::uintptr_t value = LEAddr::RTTI_TESObjectARMA; };
    template <> struct RTTITrait<TESObjectARMO>             { static constexpr std::uintptr_t value = LEAddr::RTTI_TESObjectARMO; };
    template <> struct RTTITrait<TESObjectWEAP>             { static constexpr std::uintptr_t value = LEAddr::RTTI_TESObjectWEAP; };
    template <> struct RTTITrait<TESObjectBOOK>             { static constexpr std::uintptr_t value = LEAddr::RTTI_TESObjectBOOK; };
    template <> struct RTTITrait<TESObjectLIGH>             { static constexpr std::uintptr_t value = LEAddr::RTTI_TESObjectLIGH; };
    template <> struct RTTITrait<BGSHazard>                 { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSHazard; };
    template <> struct RTTITrait<BGSProjectile>             { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSProjectile; };
    template <> struct RTTITrait<TESEffectShader>           { static constexpr std::uintptr_t value = LEAddr::RTTI_TESEffectShader; };
    template <> struct RTTITrait<TESFaction>                { static constexpr std::uintptr_t value = LEAddr::RTTI_TESFaction; };
    template <> struct RTTITrait<TESObjectACTI>             { static constexpr std::uintptr_t value = LEAddr::RTTI_TESObjectACTI; };
    template <> struct RTTITrait<TESFurniture>              { static constexpr std::uintptr_t value = LEAddr::RTTI_TESFurniture; };
    template <> struct RTTITrait<TESIdleForm>               { static constexpr std::uintptr_t value = LEAddr::RTTI_TESIdleForm; };
    template <> struct RTTITrait<TESPackage>                { static constexpr std::uintptr_t value = LEAddr::RTTI_TESPackage; };
    template <> struct RTTITrait<TESTopicInfo>              { static constexpr std::uintptr_t value = LEAddr::RTTI_TESTopicInfo; };
    template <> struct RTTITrait<BGSCameraPath>             { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSCameraPath; };
    template <> struct RTTITrait<BGSConstructibleObject>    { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSConstructibleObject; };
    template <> struct RTTITrait<TESLoadScreen>             { static constexpr std::uintptr_t value = LEAddr::RTTI_TESLoadScreen; };
    template <> struct RTTITrait<TESKey>                    { static constexpr std::uintptr_t value = LEAddr::RTTI_TESKey; };
    template <> struct RTTITrait<TESLevItem>                { static constexpr std::uintptr_t value = LEAddr::RTTI_TESLevItem; };
    template <> struct RTTITrait<TESLevCharacter>           { static constexpr std::uintptr_t value = LEAddr::RTTI_TESLevCharacter; };
    template <> struct RTTITrait<TESLevSpell>               { static constexpr std::uintptr_t value = LEAddr::RTTI_TESLevSpell; };
    template <> struct RTTITrait<TESShout>                  { static constexpr std::uintptr_t value = LEAddr::RTTI_TESShout; };
    template <> struct RTTITrait<TESImageSpaceModifier>     { static constexpr std::uintptr_t value = LEAddr::RTTI_TESImageSpaceModifier; };
    template <> struct RTTITrait<BGSHeadPart>               { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSHeadPart; };
    template <> struct RTTITrait<TESRace>                   { static constexpr std::uintptr_t value = LEAddr::RTTI_TESRace; };
    template <> struct RTTITrait<TESActorBase>              { static constexpr std::uintptr_t value = LEAddr::RTTI_TESActorBase; };
    template <> struct RTTITrait<TESNPC>                    { static constexpr std::uintptr_t value = LEAddr::RTTI_TESNPC; };
    template <> struct RTTITrait<TESWeather>                { static constexpr std::uintptr_t value = LEAddr::RTTI_TESWeather; };
    template <> struct RTTITrait<TESQuest>                  { static constexpr std::uintptr_t value = LEAddr::RTTI_TESQuest; };
    template <> struct RTTITrait<BGSScene>                  { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSScene; };
    template <> struct RTTITrait<BGSBaseAlias>              { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSBaseAlias; };
    template <> struct RTTITrait<BGSRefAlias>               { static constexpr std::uintptr_t value = LEAddr::RTTI_BGSRefAlias; };
}
