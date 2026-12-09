#include "LE/SkyrimLE.h"

#include <cstring>
#include <string>

namespace RE
{
    namespace
    {
        struct FormTypeEntry
        {
            FormType         type;
            std::string_view name;
        };

        constexpr FormTypeEntry kFormTypes[] = {
            { FormType::None, "NONE" },
            { FormType::PluginInfo, "TES4" },
            { FormType::FormGroup, "GRUP" },
            { FormType::GameSetting, "GMST" },
            { FormType::Keyword, "KYWD" },
            { FormType::LocationRefType, "LCRT" },
            { FormType::Action, "AACT" },
            { FormType::TextureSet, "TXST" },
            { FormType::MenuIcon, "MICN" },
            { FormType::Global, "GLOB" },
            { FormType::Class, "CLAS" },
            { FormType::Faction, "FACT" },
            { FormType::HeadPart, "HDPT" },
            { FormType::Eyes, "EYES" },
            { FormType::Race, "RACE" },
            { FormType::Sound, "SOUN" },
            { FormType::AcousticSpace, "ASPC" },
            { FormType::Skill, "SKIL" },
            { FormType::MagicEffect, "MGEF" },
            { FormType::Script, "SCPT" },
            { FormType::LandTexture, "LTEX" },
            { FormType::Enchantment, "ENCH" },
            { FormType::Spell, "SPEL" },
            { FormType::Scroll, "SCRL" },
            { FormType::Activator, "ACTI" },
            { FormType::TalkingActivator, "TACT" },
            { FormType::Armor, "ARMO" },
            { FormType::Book, "BOOK" },
            { FormType::Container, "CONT" },
            { FormType::Door, "DOOR" },
            { FormType::Ingredient, "INGR" },
            { FormType::Light, "LIGH" },
            { FormType::Misc, "MISC" },
            { FormType::Apparatus, "APPA" },
            { FormType::Static, "STAT" },
            { FormType::StaticCollection, "SCOL" },
            { FormType::MovableStatic, "MSTT" },
            { FormType::Grass, "GRAS" },
            { FormType::Tree, "TREE" },
            { FormType::Flora, "FLOR" },
            { FormType::Furniture, "FURN" },
            { FormType::Weapon, "WEAP" },
            { FormType::Ammo, "AMMO" },
            { FormType::NPC, "NPC_" },
            { FormType::LeveledNPC, "LVLN" },
            { FormType::KeyMaster, "KEYM" },
            { FormType::AlchemyItem, "ALCH" },
            { FormType::IdleMarker, "IDLM" },
            { FormType::Note, "NOTE" },
            { FormType::ConstructibleObject, "COBJ" },
            { FormType::Projectile, "PROJ" },
            { FormType::Hazard, "HAZD" },
            { FormType::SoulGem, "SLGM" },
            { FormType::LeveledItem, "LVLI" },
            { FormType::Weather, "WTHR" },
            { FormType::Climate, "CLMT" },
            { FormType::ShaderParticleGeometryData, "SPGD" },
            { FormType::ReferenceEffect, "RFCT" },
            { FormType::Region, "REGN" },
            { FormType::Navigation, "NAVI" },
            { FormType::Cell, "CELL" },
            { FormType::Reference, "REFR" },
            { FormType::ActorCharacter, "ACHR" },
            { FormType::ProjectileMissile, "PMIS" },
            { FormType::ProjectileArrow, "PARW" },
            { FormType::ProjectileGrenade, "PGRE" },
            { FormType::ProjectileBeam, "PBEA" },
            { FormType::ProjectileFlame, "PFLA" },
            { FormType::ProjectileCone, "PCON" },
            { FormType::ProjectileBarrier, "PBAR" },
            { FormType::PlacedHazard, "PHZD" },
            { FormType::WorldSpace, "WRLD" },
            { FormType::Land, "LAND" },
            { FormType::NavMesh, "NAVM" },
            { FormType::TLOD, "TLOD" },
            { FormType::Dialogue, "DIAL" },
            { FormType::Info, "INFO" },
            { FormType::Quest, "QUST" },
            { FormType::Idle, "IDLE" },
            { FormType::Package, "PACK" },
            { FormType::CombatStyle, "CSTY" },
            { FormType::LoadScreen, "LSCR" },
            { FormType::LeveledSpell, "LVSP" },
            { FormType::AnimatedObject, "ANIO" },
            { FormType::Water, "WATR" },
            { FormType::EffectShader, "EFSH" },
            { FormType::TOFT, "TOFT" },
            { FormType::Explosion, "EXPL" },
            { FormType::Debris, "DEBR" },
            { FormType::ImageSpace, "IMGS" },
            { FormType::ImageAdapter, "IMAD" },
            { FormType::FormList, "FLST" },
            { FormType::Perk, "PERK" },
            { FormType::BodyPartData, "BPTD" },
            { FormType::AddonNode, "ADDN" },
            { FormType::ActorValueInfo, "AVIF" },
            { FormType::CameraShot, "CAMS" },
            { FormType::CameraPath, "CPTH" },
            { FormType::VoiceType, "VTYP" },
            { FormType::MaterialType, "MATT" },
            { FormType::Impact, "IPCT" },
            { FormType::ImpactDataSet, "IPDS" },
            { FormType::Armature, "ARMA" },
            { FormType::EncounterZone, "ECZN" },
            { FormType::Location, "LCTN" },
            { FormType::Message, "MESG" },
            { FormType::Ragdoll, "RGDL" },
            { FormType::DefaultObject, "DOBJ" },
            { FormType::LightingMaster, "LGTM" },
            { FormType::MusicType, "MUSC" },
            { FormType::Footstep, "FSTP" },
            { FormType::FootstepSet, "FSTS" },
            { FormType::StoryManagerBranchNode, "SMBN" },
            { FormType::StoryManagerQuestNode, "SMQN" },
            { FormType::StoryManagerEventNode, "SMEN" },
            { FormType::DialogueBranch, "DLBR" },
            { FormType::MusicTrack, "MUST" },
            { FormType::DialogueView, "DLVW" },
            { FormType::WordOfPower, "WOOP" },
            { FormType::Shout, "SHOU" },
            { FormType::EquipSlot, "EQUP" },
            { FormType::Relationship, "RELA" },
            { FormType::Scene, "SCEN" },
            { FormType::AssociationType, "ASTP" },
            { FormType::Outfit, "OTFT" },
            { FormType::ArtObject, "ARTO" },
            { FormType::MaterialObject, "MATO" },
            { FormType::MovementType, "MOVT" },
            { FormType::SoundRecord, "SNDR" },
            { FormType::DualCastData, "DUAL" },
            { FormType::SoundCategory, "SNCT" },
            { FormType::SoundOutputModel, "SOPM" },
            { FormType::CollisionLayer, "COLL" },
            { FormType::ColorForm, "CLFM" },
            { FormType::ReverbParam, "REVB" }
        };

        constexpr std::string_view kArchetypes[] = {
            "ValueMod", "Script", "Dispel", "CureDisease", "Absorb",
            "DualValueMod", "Calm", "Demoralize", "Frenzy", "Disarm",
            "CommandSummoned", "Invisibility", "Light", "Darkness", "NightEye",
            "Lock", "Open", "BoundWeapon", "SummonCreature", "DetectLife",
            "Telekinesis", "Paralysis", "Reanimate", "SoulTrap", "TurnUndead",
            "Guide", "WerewolfFeed", "CureParalysis", "CureAddiction", "CurePoison",
            "Concussion", "ValueAndParts", "AccumulateMagnitude", "Stagger", "PeakValueMod",
            "Cloak", "Werewolf", "SlowTime", "Rally", "EnhanceWeapon",
            "SpawnHazard", "Etherealize", "Banish", "SpawnScriptedRef", "Disguise",
            "GrabActor", "VampireLord"
        };
    }

    std::string_view FormTypeToString(FormType a_type) noexcept
    {
        for (const auto& e : kFormTypes) {
            if (e.type == a_type) {
                return e.name;
            }
        }
        return "NONE";
    }

    FormType StringToFormType(std::string_view a_str) noexcept
    {
        for (const auto& e : kFormTypes) {
            if (REX::STR::IEQUALS(e.name, a_str)) {
                return e.type;
            }
        }
        return FormType::None;
    }

    std::string_view EffectArchetypeToString(std::uint32_t a_archetype) noexcept
    {
        if (a_archetype < std::size(kArchetypes)) {
            return kArchetypes[a_archetype];
        }
        return "None";
    }

    std::string_view MaterialIDToString(MATERIAL_ID a_id) noexcept
    {
        switch (a_id) {
        case MATERIAL_ID::kStoneBroken: return "StoneBroken";
        case MATERIAL_ID::kBlockBlade1Hand: return "BlockBlade1Hand";
        case MATERIAL_ID::kMeat: return "Meat";
        case MATERIAL_ID::kCarriageWheel: return "CarriageWheel";
        case MATERIAL_ID::kMetalLight: return "MetalLight";
        case MATERIAL_ID::kWoodLight: return "WoodLight";
        case MATERIAL_ID::kSnow: return "Snow";
        case MATERIAL_ID::kGravel: return "Gravel";
        case MATERIAL_ID::kChainMetal: return "ChainMetal";
        case MATERIAL_ID::kBottle: return "Bottle";
        case MATERIAL_ID::kWood: return "Wood";
        case MATERIAL_ID::kAsh: return "Ash";
        case MATERIAL_ID::kSkin: return "Skin";
        case MATERIAL_ID::kBlockBlunt: return "BlockBlunt";
        case MATERIAL_ID::kDLC1DeerSkin: return "DLC1DeerSkin";
        case MATERIAL_ID::kInsect: return "Insect";
        case MATERIAL_ID::kBarrel: return "Barrel";
        case MATERIAL_ID::kCeramicMedium: return "CeramicMedium";
        case MATERIAL_ID::kBasket: return "Basket";
        case MATERIAL_ID::kIce: return "Ice";
        case MATERIAL_ID::kGlassStairs: return "GlassStairs";
        case MATERIAL_ID::kStoneStairs: return "StoneStairs";
        case MATERIAL_ID::kWater: return "Water";
        case MATERIAL_ID::kDraugrSkeleton: return "DraugrSkeleton";
        case MATERIAL_ID::kBlade1Hand: return "Blade1Hand";
        case MATERIAL_ID::kBook: return "Book";
        case MATERIAL_ID::kCarpet: return "Carpet";
        case MATERIAL_ID::kMetalSolid: return "MetalSolid";
        case MATERIAL_ID::kAxe1Hand: return "Axe1Hand";
        case MATERIAL_ID::kBlockBlade2Hand: return "BlockBlade2Hand";
        case MATERIAL_ID::kOrganicLarge: return "OrganicLarge";
        case MATERIAL_ID::kAmulet: return "Amulet";
        case MATERIAL_ID::kWoodStairs: return "WoodStairs";
        case MATERIAL_ID::kMud: return "Mud";
        case MATERIAL_ID::kBoulderSmall: return "BoulderSmall";
        case MATERIAL_ID::kSnowStairs: return "SnowStairs";
        case MATERIAL_ID::kStoneHeavy: return "StoneHeavy";
        case MATERIAL_ID::kDragonSkeleton: return "DragonSkeleton";
        case MATERIAL_ID::kTrap: return "Trap";
        case MATERIAL_ID::kBowsStaves: return "BowsStaves";
        case MATERIAL_ID::kAlduin: return "Alduin";
        case MATERIAL_ID::kBlockBowsStaves: return "BlockBowsStaves";
        case MATERIAL_ID::kWoodAsStairs: return "WoodAsStairs";
        case MATERIAL_ID::kSteelGreatSword: return "SteelGreatSword";
        case MATERIAL_ID::kGrass: return "Grass";
        case MATERIAL_ID::kBoulderLarge: return "BoulderLarge";
        case MATERIAL_ID::kStoneAsStairs: return "StoneAsStairs";
        case MATERIAL_ID::kBlade2Hand: return "Blade2Hand";
        case MATERIAL_ID::kBottleSmall: return "BottleSmall";
        case MATERIAL_ID::kBoneActor: return "BoneActor";
        case MATERIAL_ID::kSand: return "Sand";
        case MATERIAL_ID::kMetalHeavy: return "MetalHeavy";
        case MATERIAL_ID::kIceForm: return "IceForm";
        case MATERIAL_ID::kDragon: return "Dragon";
        case MATERIAL_ID::kBlade1HandSmall: return "Blade1HandSmall";
        case MATERIAL_ID::kSkinSmall: return "SkinSmall";
        case MATERIAL_ID::kPotsPans: return "PotsPans";
        case MATERIAL_ID::kSkinSkeleton: return "SkinSkeleton";
        case MATERIAL_ID::kBlunt1Hand: return "Blunt1Hand";
        case MATERIAL_ID::kStoneStairsBroken: return "StoneStairsBroken";
        case MATERIAL_ID::kSkinLarge: return "SkinLarge";
        case MATERIAL_ID::kOrganic: return "Organic";
        case MATERIAL_ID::kBone: return "Bone";
        case MATERIAL_ID::kWoodHeavy: return "WoodHeavy";
        case MATERIAL_ID::kChain: return "Chain";
        case MATERIAL_ID::kDirt: return "Dirt";
        case MATERIAL_ID::kArmorLight: return "ArmorLight";
        case MATERIAL_ID::kShieldLight: return "ShieldLight";
        case MATERIAL_ID::kCoin: return "Coin";
        case MATERIAL_ID::kBlockBlunt2Hand: return "BlockBlunt2Hand";
        case MATERIAL_ID::kShieldHeavy: return "ShieldHeavy";
        case MATERIAL_ID::kArmorHeavy: return "ArmorHeavy";
        case MATERIAL_ID::kArrow: return "Arrow";
        case MATERIAL_ID::kGlass: return "Glass";
        case MATERIAL_ID::kStone: return "Stone";
        case MATERIAL_ID::kWaterPuddle: return "WaterPuddle";
        case MATERIAL_ID::kCloth: return "Cloth";
        case MATERIAL_ID::kSkinMetalSmall: return "SkinMetalSmall";
        case MATERIAL_ID::kWard: return "Ward";
        case MATERIAL_ID::kWeb: return "Web";
        case MATERIAL_ID::kTrailerSteelSword: return "TrailerSteelSword";
        case MATERIAL_ID::kBlunt2Hand: return "Blunt2Hand";
        case MATERIAL_ID::kDLC1SwingingBridge: return "DLC1SwingingBridge";
        case MATERIAL_ID::kBoulderMedium: return "BoulderMedium";
        case MATERIAL_ID::kGhost: return "Ghost";
        case MATERIAL_ID::kCharacterBumper: return "CharacterBumper";
        case MATERIAL_ID::kSkinMetalLarge: return "SkinMetalLarge";
        case MATERIAL_ID::kDLC1SabreCatPelt: return "DLC1SabreCatPelt";
        case MATERIAL_ID::kBlockAxe: return "BlockAxe";
        default: return "None";
        }
    }

    // =========================================================================
    // BGSKeywordForm & TESForm Helpers
    // =========================================================================
    bool BGSKeywordForm::HasKeyword(const BGSKeyword* a_keyword) const
    {
        if (!a_keyword || !keywords) {
            return false;
        }
        for (std::uint32_t i = 0; i < numKeywords; ++i) {
            if (keywords[i] == a_keyword) {
                return true;
            }
        }
        return false;
    }

    bool BGSKeywordForm::HasKeywordID(FormID a_formID) const noexcept
    {
        if (!keywords) {
            return false;
        }
        for (std::uint32_t i = 0; i < numKeywords; ++i) {
            if (keywords[i] && keywords[i]->formID == a_formID) {
                return true;
            }
        }
        return false;
    }

    bool BGSKeywordForm::HasKeywordString(std::string_view a_editorID) const noexcept
    {
        if (!keywords || a_editorID.empty()) {
            return false;
        }
        for (std::uint32_t i = 0; i < numKeywords; ++i) {
            if (keywords[i] && REX::STR::IEQUALS(keywords[i]->formEditorID.c_str(), a_editorID)) {
                return true;
            }
        }
        return false;
    }

    bool BGSKeywordForm::AddKeyword(BGSKeyword* a_keyword) noexcept
    {
        if (!a_keyword || HasKeyword(a_keyword)) {
            return false;
        }
        auto* newArr = static_cast<BGSKeyword**>(FormHeap_Allocate(sizeof(BGSKeyword*) * (numKeywords + 1)));
        if (!newArr) {
            return false;
        }
        if (keywords && numKeywords > 0) {
            std::memcpy(newArr, keywords, sizeof(BGSKeyword*) * numKeywords);
        }
        newArr[numKeywords] = a_keyword;
        if (keywords) {
            FormHeap_Free(keywords);
        }
        keywords = newArr;
        ++numKeywords;
        return true;
    }

    bool BGSKeywordForm::RemoveKeyword(std::uint32_t a_index) noexcept
    {
        if (!keywords || a_index >= numKeywords) {
            return false;
        }
        for (std::uint32_t i = a_index; i + 1 < numKeywords; ++i) {
            keywords[i] = keywords[i + 1];
        }
        --numKeywords;
        return true;
    }

    bool BGSKeywordForm::RemoveKeyword(BGSKeyword* a_keyword) noexcept
    {
        if (auto idx = GetKeywordIndex(a_keyword); idx.has_value()) {
            return RemoveKeyword(*idx);
        }
        return false;
    }

    bool TESForm::IsInventoryObject() const noexcept
    {
        switch (formType) {
        case FormType::Armor:
        case FormType::Book:
        case FormType::Ingredient:
        case FormType::Light:
        case FormType::Misc:
        case FormType::Apparatus:
        case FormType::Weapon:
        case FormType::Ammo:
        case FormType::KeyMaster:
        case FormType::AlchemyItem:
        case FormType::Note:
        case FormType::SoulGem:
        case FormType::Scroll:
            return true;
        default:
            return false;
        }
    }

    const char* TESForm::GetName() const noexcept
    {
        if (auto* full = As<TESFullName>(); full) {
            return full->GetFullName();
        }
        return "";
    }

    std::int32_t TESForm::GetGoldValue() const noexcept
    {
        if (auto* val = As<TESValueForm>(); val) {
            return val->value;
        }
        if (formType == FormType::AlchemyItem) {
            return static_cast<const AlchemyItem*>(this)->data.costOverride;
        }
        return 0;
    }

    float TESForm::GetWeight() const noexcept
    {
        if (auto* wt = As<TESWeightForm>(); wt) {
            return wt->weight;
        }
        return 0.0f;
    }

    BGSKeywordForm* TESForm::AsKeywordForm() noexcept
    {
#ifndef PO3_PE_UNIT_TESTS
        using fn_t = BGSKeywordForm*(__cdecl*)(TESForm*);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_TESForm_GetKeywordListFor))(this);
#else
        return As<BGSKeywordForm>();
#endif
    }

    const BGSKeywordForm* TESForm::AsKeywordForm() const noexcept
    {
        return const_cast<TESForm*>(this)->AsKeywordForm();
    }

    bool TESForm::HasKeywordInArray(const std::vector<BGSKeyword*>& a_keywords, bool a_matchAll) const noexcept
    {
        auto* kf = AsKeywordForm();
        if (!kf || a_keywords.empty()) {
            return false;
        }
        if (a_matchAll) {
            for (auto* kw : a_keywords) {
                if (kw && !kf->HasKeyword(kw)) {
                    return false;
                }
            }
            return true;
        }
        for (auto* kw : a_keywords) {
            if (kw && kf->HasKeyword(kw)) {
                return true;
            }
        }
        return false;
    }

    bool TESForm::HasKeywordInList(BGSListForm* a_list, bool a_matchAll) const noexcept
    {
        auto* kf = AsKeywordForm();
        if (!kf || !a_list) {
            return false;
        }
        bool any = false;
        bool allMatch = true;
        bool hadAnyKw = false;
        a_list->ForEachForm([&](TESForm& a_form) {
            if (auto* kw = a_form.As<BGSKeyword>()) {
                hadAnyKw = true;
                if (kf->HasKeyword(kw)) {
                    any = true;
                    if (!a_matchAll) {
                        return BSContainer::ForEachResult::kStop;
                    }
                } else {
                    allMatch = false;
                    if (a_matchAll) {
                        return BSContainer::ForEachResult::kStop;
                    }
                }
            }
            return BSContainer::ForEachResult::kContinue;
        });
        return a_matchAll ? (hadAnyKw && allMatch) : any;
    }

    bool TESForm::HasKeywordByEditorID(std::string_view a_editorID) const noexcept
    {
        auto* kf = AsKeywordForm();
        return kf && kf->HasKeywordString(a_editorID);
    }

    bool TESObjectREFR::HasKeywordByEditorID(std::string_view a_editorID) const noexcept
    {
        if (baseForm && baseForm->HasKeywordByEditorID(a_editorID)) {
            return true;
        }
        return false;
    }

    bool BGSListForm::HasForm(const TESForm* a_form) const noexcept
    {
        return a_form && HasForm(a_form->formID);
    }

    bool BGSListForm::HasForm(FormID a_formID) const noexcept
    {
        for (auto* f : forms) {
            if (f && f->formID == a_formID) {
                return true;
            }
        }
        if (scriptAddedTempForms) {
            for (auto id : *scriptAddedTempForms) {
                if (id == a_formID) {
                    return true;
                }
            }
        }
        return false;
    }

    bool TESObjectARMA::IsValidRace(TESRace* a_race) const noexcept
    {
        if (!a_race) {
            return false;
        }
        if (race == a_race) {
            return true;
        }
        for (auto* r : additionalRaces) {
            if (r == a_race) {
                return true;
            }
        }
        return false;
    }

    void TESObjectARMA::GetNodeName(char* a_dstBuff, TESObjectREFR* a_refr, TESObjectARMO* a_armor, float a_weightOverride) const noexcept
    {
        if (!a_dstBuff || !a_refr || !a_armor) {
            return;
        }
        float weight = a_refr->GetWeight();
        if (auto* npc = a_refr->baseForm ? a_refr->baseForm->As<TESNPC>() : nullptr) {
            if (auto* root = npc->GetRootTemplate()) {
                weight = root->weight;
            }
        }
        weight /= 100.0f;
        if (a_weightOverride >= 0.0f) {
            weight = a_weightOverride;
        }
        weight *= 100.0f;
        std::uint32_t sex = 0;
        if (auto* npc = a_refr->baseForm ? a_refr->baseForm->As<TESNPC>() : nullptr) {
            sex = static_cast<std::uint32_t>(npc->GetSex());
        }
        std::snprintf(a_dstBuff, 260, " (%08X)[%u]/ (%08X) [%2.0f%%]", formID, sex, a_armor->formID, weight);
    }

    TESObjectREFR* BGSRefAlias::GetReference() const noexcept
    {
        if (!owningQuest) {
            return nullptr;
        }
        auto handle = owningQuest->GetAliasedRef(aliasID);
        auto ptr = handle.get();
        return ptr.get();
    }

    Actor* BGSRefAlias::GetActorReference() const noexcept
    {
        auto* refr = GetReference();
        return (refr && refr->IsActor()) ? static_cast<Actor*>(refr) : nullptr;
    }

    BGSIdleCollection* BGSIdleCollection::Create() noexcept
    {
        auto* mem = FormHeap_Allocate(sizeof(BGSIdleCollection));
        if (!mem) {
            return nullptr;
        }
        std::memset(mem, 0, sizeof(BGSIdleCollection));
        return new (mem) BGSIdleCollection();
    }

    bool BGSIdleCollection::AddIdle(TESIdleForm* a_idle) noexcept
    {
        if (!a_idle) {
            return false;
        }
        const auto curCount = static_cast<std::uint8_t>(idleCount);
        for (std::uint8_t i = 0; i < curCount; ++i) {
            if (idles && idles[i] == a_idle) {
                return false;
            }
        }
        auto* arr = static_cast<TESIdleForm**>(FormHeap_Allocate(sizeof(TESIdleForm*) * (curCount + 1)));
        if (!arr) {
            return false;
        }
        if (idles && curCount > 0) {
            std::memcpy(arr, idles, sizeof(TESIdleForm*) * curCount);
            FormHeap_Free(idles);
        }
        arr[curCount] = a_idle;
        idles = arr;
        idleCount = static_cast<std::int8_t>(curCount + 1);
        return true;
    }

    bool BGSIdleCollection::RemoveIdle(TESIdleForm* a_idle) noexcept
    {
        if (!a_idle || !idles || idleCount <= 0) {
            return false;
        }
        const auto curCount = static_cast<std::uint8_t>(idleCount);
        for (std::uint8_t i = 0; i < curCount; ++i) {
            if (idles[i] == a_idle) {
                for (std::uint8_t j = i; j + 1 < curCount; ++j) {
                    idles[j] = idles[j + 1];
                }
                idleCount = static_cast<std::int8_t>(curCount - 1);
                return true;
            }
        }
        return false;
    }

    BGSRelationship* BGSRelationship::GetRelationship(TESNPC* a_npc1, TESNPC* a_npc2) noexcept
    {
        if (!a_npc1 || !a_npc2 || !a_npc1->relationships) {
            return nullptr;
        }
        for (auto* rel : *a_npc1->relationships) {
            if (rel && ((rel->npc1 == a_npc1 && rel->npc2 == a_npc2) || (rel->npc1 == a_npc2 && rel->npc2 == a_npc1))) {
                return rel;
            }
        }
        return nullptr;
    }

    // =========================================================================
    // TESDataHandler
    // =========================================================================
    const TESFile* TESDataHandler::LookupModByName(std::string_view a_modName) const noexcept
    {
        for (std::uint32_t i = 0; i < modList.loadedModCount && i < 0xFF; ++i) {
            if (auto* f = modList.loadedMods[i]; f && REX::STR::IEQUALS(f->fileName, a_modName)) {
                return f;
            }
        }
        return nullptr;
    }

    std::optional<std::uint8_t> TESDataHandler::GetModIndex(std::string_view a_modName) const noexcept
    {
        if (auto* f = LookupModByName(a_modName)) {
            return f->compileIndex;
        }
        return std::nullopt;
    }

    TESForm* TESDataHandler::LookupForm(FormID a_localFormID, std::string_view a_modName) const noexcept
    {
        auto idx = GetModIndex(a_modName);
        if (!idx.has_value()) {
            return nullptr;
        }
        const FormID fullID = (static_cast<FormID>(*idx) << 24) | (a_localFormID & 0x00FFFFFF);
        return TESForm::LookupByID(fullID);
    }

    // =========================================================================
    // Graphics: NiExtraData Creation, Scenegraph Traversal, Collision
    // =========================================================================
    NiBooleanExtraData* NiBooleanExtraData::Create(const BSFixedString& a_name, bool a_value) noexcept
    {
        auto* mem = FormHeap_Allocate(sizeof(NiBooleanExtraData));
        if (!mem) {
            return nullptr;
        }
        std::memset(mem, 0, sizeof(NiBooleanExtraData));
#ifndef PO3_PE_UNIT_TESTS
        // Verified TESV.exe 1.9.32.0 NiBooleanExtraData vtable = 0x0111CBD4
        *reinterpret_cast<std::uintptr_t*>(mem) = LEAddr::Reloc(0x0111CBD4);
        auto* obj = reinterpret_cast<NiBooleanExtraData*>(mem);
#else
        auto* obj = new (mem) NiBooleanExtraData();
#endif
        obj->name = a_name;
        obj->data = a_value;
        return obj;
    }

    NiIntegerExtraData* NiIntegerExtraData::Create(const BSFixedString& a_name, std::int32_t a_value) noexcept
    {
        auto* mem = FormHeap_Allocate(sizeof(NiIntegerExtraData));
        if (!mem) {
            return nullptr;
        }
        std::memset(mem, 0, sizeof(NiIntegerExtraData));
#ifndef PO3_PE_UNIT_TESTS
        // Verified TESV.exe 1.9.32.0 NiIntegerExtraData vtable = 0x0111C6FC
        *reinterpret_cast<std::uintptr_t*>(mem) = LEAddr::Reloc(0x0111C6FC);
        auto* obj = reinterpret_cast<NiIntegerExtraData*>(mem);
#else
        auto* obj = new (mem) NiIntegerExtraData();
#endif
        obj->name = a_name;
        obj->value = a_value;
        return obj;
    }

    NiStringsExtraData* NiStringsExtraData::Create(const BSFixedString& a_name, const std::vector<BSFixedString>& a_strings) noexcept
    {
        auto* mem = FormHeap_Allocate(sizeof(NiStringsExtraData));
        if (!mem) {
            return nullptr;
        }
        std::memset(mem, 0, sizeof(NiStringsExtraData));
#ifndef PO3_PE_UNIT_TESTS
        // Verified TESV.exe 1.9.32.0 NiStringsExtraData vtable = 0x01117B2C
        *reinterpret_cast<std::uintptr_t*>(mem) = LEAddr::Reloc(0x01117B2C);
        auto* obj = reinterpret_cast<NiStringsExtraData*>(mem);
#else
        auto* obj = new (mem) NiStringsExtraData();
#endif
        obj->name = a_name;
        obj->size = static_cast<std::uint32_t>(a_strings.size());
        if (obj->size > 0) {
            obj->value = static_cast<char**>(FormHeap_Allocate(sizeof(char*) * obj->size));
            for (std::uint32_t i = 0; i < obj->size; ++i) {
                const auto* src = a_strings[i].c_str();
                const auto len = std::strlen(src) + 1;
                obj->value[i] = static_cast<char*>(FormHeap_Allocate(len));
                std::memcpy(obj->value[i], src, len);
            }
        }
        return obj;
    }

    std::optional<std::uint32_t> NiStringsExtraData::GetIndex(const BSFixedString& a_str) const noexcept
    {
        if (!value || !size) {
            return std::nullopt;
        }
        for (std::uint32_t i = 0; i < size; ++i) {
            if (value[i] && REX::STR::IEQUALS(value[i], a_str.c_str())) {
                return i;
            }
        }
        return std::nullopt;
    }

    bool NiStringsExtraData::Insert(const BSFixedString& a_str) noexcept
    {
        if (GetIndex(a_str).has_value()) {
            return false;
        }
        auto* newArr = static_cast<char**>(FormHeap_Allocate(sizeof(char*) * (size + 1)));
        if (!newArr) {
            return false;
        }
        if (value && size > 0) {
            std::memcpy(newArr, value, sizeof(char*) * size);
            FormHeap_Free(value);
        }
        const auto* src = a_str.c_str();
        const auto len = std::strlen(src) + 1;
        newArr[size] = static_cast<char*>(FormHeap_Allocate(len));
        std::memcpy(newArr[size], src, len);
        value = newArr;
        ++size;
        return true;
    }

    bool NiStringsExtraData::Remove(const BSFixedString& a_str) noexcept
    {
        auto idx = GetIndex(a_str);
        if (!idx.has_value()) {
            return false;
        }
        if (value[*idx]) {
            FormHeap_Free(value[*idx]);
        }
        for (std::uint32_t i = *idx; i + 1 < size; ++i) {
            value[i] = value[i + 1];
        }
        --size;
        return true;
    }

    bool NiStringsExtraData::Replace(const BSFixedString& a_old, const BSFixedString& a_new) noexcept
    {
        auto idx = GetIndex(a_old);
        if (!idx.has_value()) {
            return false;
        }
        if (value[*idx]) {
            FormHeap_Free(value[*idx]);
        }
        const auto* src = a_new.c_str();
        const auto len = std::strlen(src) + 1;
        value[*idx] = static_cast<char*>(FormHeap_Allocate(len));
        std::memcpy(value[*idx], src, len);
        return true;
    }

    NiAVObject* NiAVObject::GetObjectByNameSafe(const BSFixedString& a_name) noexcept
    {
        if (name == a_name) {
            return this;
        }
        if (auto* node = AsNode()) {
            for (std::uint16_t i = 0; i < node->children.size(); ++i) {
                if (auto* child = node->children[i].get()) {
                    if (auto* found = child->GetObjectByNameSafe(a_name)) {
                        return found;
                    }
                }
            }
        }
        return nullptr;
    }

    NiGeometry* NiAVObject::GetFirstGeometryOfShaderType(std::uint32_t a_feature) noexcept
    {
        NiGeometry* found = nullptr;
        const auto target = static_cast<BSShaderMaterial::Feature>(a_feature);
        BSVisit::TraverseScenegraphGeometries(this, [&](BSGeometry* a_geom) {
            if (auto* prop = a_geom->GetLightingShaderProperty(); prop && prop->material && prop->material->GetFeature() == target) {
                found = a_geom;
                return BSVisit::BSVisitControl::kStop;
            }
            return BSVisit::BSVisitControl::kContinue;
        });
        return found;
    }

    bool NiAVObject::HasShaderType(std::uint32_t a_feature) noexcept
    {
        return GetFirstGeometryOfShaderType(a_feature) != nullptr;
    }

    void NiAVObject::UpdateBodyTint(const NiColor& a_color) noexcept
    {
#ifndef PO3_PE_UNIT_TESTS
        if (auto* node = AsNode()) {
            NiColorA val{ a_color.red, a_color.green, a_color.blue, 1.0f };
            NiColorA* ptr = &val;
            using fn_t = std::uint32_t(__cdecl*)(NiNode*, NiColorA**);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_UpdateModelSkin))(node, &ptr);
            return;
        }
#endif
        BSVisit::TraverseScenegraphGeometries(this, [&](BSGeometry* a_geom) {
            if (auto* prop = a_geom->GetLightingShaderProperty(); prop && prop->material &&
                prop->material->GetFeature() == BSShaderMaterial::Feature::kFaceGenRGBTint) {
                static_cast<BSLightingShaderMaterialFacegenTint*>(prop->material)->tintColor = a_color;
            }
            return BSVisit::BSVisitControl::kContinue;
        });
    }

    void NiAVObject::UpdateHairColor(const NiColor& a_color) noexcept
    {
#ifndef PO3_PE_UNIT_TESTS
        if (auto* node = AsNode()) {
            NiColorA val{ a_color.red, a_color.green, a_color.blue, 1.0f };
            NiColorA* ptr = &val;
            using fn_t = std::uint32_t(__cdecl*)(NiNode*, NiColorA**);
            reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_UpdateModelHair))(node, &ptr);
            return;
        }
#endif
        BSVisit::TraverseScenegraphGeometries(this, [&](BSGeometry* a_geom) {
            if (auto* prop = a_geom->GetLightingShaderProperty(); prop && prop->material &&
                prop->material->GetFeature() == BSShaderMaterial::Feature::kHairTint) {
                static_cast<BSLightingShaderMaterialHairTint*>(prop->material)->tintColor = a_color;
            }
            return BSVisit::BSVisitControl::kContinue;
        });
    }

    void NiAVObject::UpdateMaterialAlpha(float a_alpha, bool a_doOnlySkin) noexcept
    {
        BSVisit::TraverseScenegraphGeometries(this, [&](BSGeometry* a_geom) {
            if (auto* prop = a_geom->GetLightingShaderProperty(); prop && prop->material) {
                if (a_doOnlySkin) {
                    const auto feat = prop->material->GetFeature();
                    if (feat == BSShaderMaterial::Feature::kFaceGenRGBTint || feat == BSShaderMaterial::Feature::kFaceGen) {
                        prop->material->materialAlpha = a_alpha;
                    }
                } else {
                    prop->material->materialAlpha = a_alpha;
                }
            }
            return BSVisit::BSVisitControl::kContinue;
        });
    }

    void NiAVObject::UpdateRigidConstraints(bool a_enable) noexcept
    {
        (void)a_enable;
    }

    void NiAVObject::SetCollisionLayer(COL_LAYER a_layer) noexcept
    {
        BSVisit::TraverseScenegraphCollision(this, [&](bhkNiCollisionObject* a_col) {
            if (a_col && a_col->body && a_col->body->referencedObject) {
                a_col->body->referencedObject->collidable.collisionFilterInfo.SetCollisionLayer(a_layer);
            }
            return BSVisit::BSVisitControl::kContinue;
        });
    }

    void NiAVObject::SetCollisionLayerAndGroup(COL_LAYER a_layer, std::uint32_t a_group) noexcept
    {
        BSVisit::TraverseScenegraphCollision(this, [&](bhkNiCollisionObject* a_col) {
            if (a_col && a_col->body && a_col->body->referencedObject) {
                auto& f = a_col->body->referencedObject->collidable.collisionFilterInfo;
                f.SetCollisionLayer(a_layer);
                f.SetSystemGroup(a_group);
            }
            return BSVisit::BSVisitControl::kContinue;
        });
    }

    namespace BSVisit
    {
        BSVisitControl TraverseScenegraphGeometries(NiAVObject* a_object, std::function<BSVisitControl(BSGeometry*)> a_func)
        {
            if (!a_object) {
                return BSVisitControl::kContinue;
            }
            if (auto* geom = a_object->AsGeometry()) {
                if (a_func(geom) == BSVisitControl::kStop) {
                    return BSVisitControl::kStop;
                }
            }
            if (auto* node = a_object->AsNode()) {
                for (std::uint16_t i = 0; i < node->children.size(); ++i) {
                    if (auto* child = node->children[i].get()) {
                        if (TraverseScenegraphGeometries(child, a_func) == BSVisitControl::kStop) {
                            return BSVisitControl::kStop;
                        }
                    }
                }
            }
            return BSVisitControl::kContinue;
        }

        BSVisitControl TraverseScenegraphCollision(NiAVObject* a_object, std::function<BSVisitControl(bhkNiCollisionObject*)> a_func)
        {
            if (!a_object) {
                return BSVisitControl::kContinue;
            }
            if (a_object->collisionObject) {
                if (a_func(a_object->collisionObject.get()) == BSVisitControl::kStop) {
                    return BSVisitControl::kStop;
                }
            }
            if (auto* node = a_object->AsNode()) {
                for (std::uint16_t i = 0; i < node->children.size(); ++i) {
                    if (auto* child = node->children[i].get()) {
                        if (TraverseScenegraphCollision(child, a_func) == BSVisitControl::kStop) {
                            return BSVisitControl::kStop;
                        }
                    }
                }
            }
            return BSVisitControl::kContinue;
        }
    }

    // =========================================================================
    // TESObjectREFR & Actor Helpers (verified 32-bit LE ABI)
    // =========================================================================
    TESObjectREFR::InventoryItemMap TESObjectREFR::GetInventory(std::function<bool(TESBoundObject&)> a_filter)
    {
        InventoryItemMap results;

        if (auto* container = GetContainer()) {
            container->ForEachContainerObject([&](TESContainer::ContainerObject& a_entry) {
                if (auto* obj = a_entry.obj ? a_entry.obj->As<TESBoundObject>() : nullptr; obj && a_filter(*obj)) {
                    auto it = results.find(obj);
                    if (it == results.end()) {
                        auto entry = std::make_unique<InventoryEntryData>();
                        entry->object = obj;
                        entry->extraLists = nullptr;
                        entry->countDelta = a_entry.count;
                        results.emplace(obj, std::make_pair(a_entry.count, std::move(entry)));
                    } else {
                        it->second.first += a_entry.count;
                        it->second.second->countDelta += a_entry.count;
                    }
                }
                return BSContainer::ForEachResult::kContinue;
            });
        }

        if (auto* changes = GetInventoryChanges(true); changes && changes->entryList) {
            for (auto* entry : *changes->entryList) {
                if (!entry || !entry->object || !a_filter(*entry->object)) {
                    continue;
                }
                auto it = results.find(entry->object);
                if (it == results.end()) {
                    auto copy = std::make_unique<InventoryEntryData>(*entry);
                    results.emplace(entry->object, std::make_pair(entry->countDelta, std::move(copy)));
                } else {
                    it->second.first += entry->countDelta;
                    it->second.second->countDelta += entry->countDelta;
                    if (entry->extraLists) {
                        it->second.second->extraLists = entry->extraLists;
                    }
                }
            }
        }

        return results;
    }

    bool TESObjectREFR::IsPointSubmergedMoreThan(const NiPoint3& a_pos, TESObjectCELL* a_cell, float a_waterLevel) const noexcept
    {
        auto* cell = a_cell ? a_cell : parentCell;
        if (!cell) {
            return false;
        }
        constexpr float kInvalidWaterHeight = -2147483648.0f;
        if (!cell->cellFlags.any(TESObjectCELL::Flag::kHasWater) || cell->waterHeight <= kInvalidWaterHeight + 1.0f) {
            return false;
        }
        const float depth = cell->waterHeight - a_pos.z;
        if (depth <= 0.0f) {
            return false;
        }
        const auto bmin = GetBoundMin();
        const auto bmax = GetBoundMax();
        const float height = std::max(1.0f, bmax.z - bmin.z);
        return (depth / height) >= a_waterLevel;
    }

    NiAVObject* TESObjectWEAP::GetFireNode(NiAVObject* a_root) const noexcept
    {
        if (!a_root) {
            return nullptr;
        }
        return a_root->GetObjectByNameSafe(BSFixedString("ProjectileNode"));
    }

    NiAVObject* AIProcess::GetMagicNode(const NiPointer<BipedAnim>& a_biped) const noexcept
    {
        if (a_biped && a_biped->root) {
            return a_biped->root->GetObjectByNameSafe(FixedStrings::GetSingleton()->npcRMagicNode);
        }
        return nullptr;
    }

    NiAVObject* AIProcess::GetWeaponNode(const NiPointer<BipedAnim>& a_biped) const noexcept
    {
        if (a_biped && a_biped->root) {
            if (auto* n = a_biped->root->GetObjectByNameSafe(BSFixedString("WEAPON"))) {
                return n;
            }
            return a_biped->root->GetObjectByNameSafe(BSFixedString("SHIELD"));
        }
        return nullptr;
    }

    bool Actor::IsInFaction(const TESFaction* a_faction) const noexcept
    {
        if (!a_faction) {
            return false;
        }
#ifdef PO3_PE_UNIT_TESTS
        return false;
#else
        // Verified TESV.exe 1.9.32.0 Actor vtable slot 0xF8 (classic-re Actor.h:1171)
        const auto* const* vtbl = *reinterpret_cast<const void* const* const*>(this);
        using fn_t = bool(__thiscall*)(const Actor*, const TESFaction*);
        return reinterpret_cast<fn_t>(vtbl[0xF8])(this, a_faction);
#endif
    }

    bool Actor::IsCasting(MagicItem* a_spell) const noexcept
    {
        if (!a_spell) {
            return false;
        }
        for (auto* caster : magicCasters) {
            if (caster && caster->currentSpell == a_spell) {
                return true;
            }
        }
        return false;
    }

    bool Actor::DoDamage(float a_damage, Actor* a_source, bool a_noKill) noexcept
    {
        if (a_damage <= 0.0f) {
            return false;
        }
        const float prevHealth = GetActorValue(ActorValue::kHealth);
        float delta = a_damage;
        if (a_noKill && prevHealth - delta <= 1.0f) {
            delta = std::max(0.0f, prevHealth - 1.0f);
        }
        RestoreActorValue(ACTOR_VALUE_MODIFIER::kDamage, ActorValue::kHealth, -delta);
        const float curHealth = GetActorValue(ActorValue::kHealth);
        if (!a_noKill && curHealth <= 0.0f && !IsDead()) {
#ifndef PO3_PE_UNIT_TESTS
            // Verified TESV.exe 1.9.32.0 Actor::KillIfNoHealth vtable slot 0x103 (classic-re Actor.h:1186)
            const auto* const* vtbl = *reinterpret_cast<const void* const* const*>(this);
            using fn_t = void(__thiscall*)(Actor*, Actor*, float);
            reinterpret_cast<fn_t>(vtbl[0x103])(this, a_source, curHealth);
#else
            (void)a_source;
#endif
            return true;
        }
        return false;
    }

    bool Actor::IsPowerAttacking() const noexcept
    {
        bool val = false;
        if (GetGraphVariableBool(BSFixedString("bIsPowerAttacking"), val)) {
            return val;
        }
        return false;
    }

    TESFaction* Actor::GetVendorFaction() const noexcept
    {
        auto* npc = GetActorBase();
        if (!npc) {
            return nullptr;
        }
        for (const auto& rank : npc->factions) {
            if (rank.faction && rank.rank >= 0 && rank.faction->IsVendor()) {
                return rank.faction;
            }
        }
        return nullptr;
    }

    bool Actor::CanOfferServices() const noexcept
    {
        return GetVendorFaction() != nullptr;
    }

    bool Actor::GetMount(NiPointer<Actor>& a_out) const noexcept
    {
        a_out.reset();
        if (this == PlayerCharacter::GetSingleton()) {
            const auto* pc = static_cast<const PlayerCharacter*>(this);
            if (auto horse = pc->lastRiddenHorse.get(); horse && extraList.HasType(ExtraDataType::kInteraction)) {
                a_out = horse;
                return true;
            }
        }
        return false;
    }

    bool Actor::GetMountedBy(NiPointer<Actor>& a_out) const noexcept
    {
        a_out.reset();
        if (auto* pc = PlayerCharacter::GetSingleton()) {
            if (auto horse = pc->lastRiddenHorse.get(); horse.get() == this && pc->extraList.HasType(ExtraDataType::kInteraction)) {
                a_out = NiPointer<Actor>(pc);
                return true;
            }
        }
        return false;
    }

    float Actor::GetHeading(bool a_ignoreRaceSettings) const noexcept
    {
#ifdef PO3_PE_UNIT_TESTS
        (void)a_ignoreRaceSettings;
        return angle.z;
#else
        // Verified TESV.exe 1.9.32.0 Actor::GetHeading vtable slot 0xA3 (classic-re Actor.h:1086)
        const auto* const* vtbl = *reinterpret_cast<const void* const* const*>(this);
        using fn_t = float(__thiscall*)(const Actor*, bool);
        return reinterpret_cast<fn_t>(vtbl[0xA3])(this, a_ignoreRaceSettings);
#endif
    }

    float Actor::GetAimAngle() const noexcept
    {
#ifdef PO3_PE_UNIT_TESTS
        return angle.x;
#else
        // Verified TESV.exe 1.9.32.0 Actor::GetAimPitch = 0x006C3490 (classic-re Actor.h:1347)
        using fn_t = float(__thiscall*)(const Actor*);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(0x006C3490))(this);
#endif
    }

    float Actor::GetAimHeading() const noexcept
    {
#ifdef PO3_PE_UNIT_TESTS
        return angle.z;
#else
        // Verified TESV.exe 1.9.32.0 Actor::GetAimYaw = 0x006C3420 (classic-re Actor.h:1348)
        using fn_t = float(__thiscall*)(const Actor*);
        return reinterpret_cast<fn_t>(LEAddr::Reloc(0x006C3420))(this);
#endif
    }

    void Actor::Unk_117(NiPoint3& a_pos) noexcept
    {
#ifndef PO3_PE_UNIT_TESTS
        // Verified TESV.exe 1.9.32.0 Actor::AdjustProjectileSpawnPosition vtable slot 0x116 (classic-re Actor.h:1214)
        const auto* const* vtbl = *reinterpret_cast<const void* const* const*>(this);
        using fn_t = void(__thiscall*)(Actor*, NiPoint3*);
        reinterpret_cast<fn_t>(vtbl[0x116])(this, &a_pos);
#else
        (void)a_pos;
#endif
    }

    void Actor::Unk_A0(NiAVObject* a_node, float& a_angleX, float& a_angleZ, NiPoint3& a_origin) const noexcept
    {
        (void)a_node;
        (void)a_origin;
        a_angleX = GetAimAngle();
        a_angleZ = GetAimHeading();
    }

    void Actor::DeselectSpell(SpellItem* a_spell) noexcept
    {
        if (!a_spell) {
            return;
        }
        for (auto*& sp : selectedSpells) {
            if (sp == a_spell) {
                sp = nullptr;
            }
        }
        if (selectedPower == a_spell) {
            selectedPower = nullptr;
        }
    }

    void Actor::SetRefraction(bool a_enable, float a_refraction) noexcept
    {
#ifndef PO3_PE_UNIT_TESTS
        // Verified TESV.exe 1.9.32.0 Actor::UpdateRefractionProperty = 0x006E9780 (libSkyrim Actor.h:253)
        using fn_t = void(__thiscall*)(Actor*, std::uint8_t, float);
        reinterpret_cast<fn_t>(LEAddr::Reloc(0x006E9780))(this, a_enable ? 1u : 0u, a_refraction);
#else
        (void)a_enable; (void)a_refraction;
#endif
    }

    void Actor::UpdateAlpha() noexcept
    {
#ifndef PO3_PE_UNIT_TESTS
        // Verified TESV.exe 1.9.32.0 Actor::UpdateRefractionWithExtraData = 0x006E9EC0 (libSkyrim Actor.h:282)
        using fn_t = void(__thiscall*)(Actor*);
        reinterpret_cast<fn_t>(LEAddr::Reloc(0x006E9EC0))(this);
#endif
    }

    void Actor::SetAlpha(float a_alpha) noexcept
    {
#ifndef PO3_PE_UNIT_TESTS
        // Verified TESV.exe 1.9.32.0 Actor::UpdateRefraction = 0x006E9190 (libSkyrim Actor.h:283)
        using fn_t = void(__thiscall*)(Actor*, float);
        reinterpret_cast<fn_t>(LEAddr::Reloc(0x006E9190))(this, a_alpha);
#else
        (void)a_alpha;
#endif
    }

    ActorPtr Actor::GetCommandingActor() const noexcept
    {
        auto* effects = const_cast<Actor*>(this)->GetActiveEffectList();
        if (!effects) {
            return {};
        }
        for (auto* eff : *effects) {
            if (!eff || eff->flags.any(ActiveEffect::Flag::kInactive, ActiveEffect::Flag::kDispelled)) {
                continue;
            }
            if (auto* base = eff->GetBaseObject()) {
                const auto arch = base->GetArchetype();
                if (arch == EffectSetting::Archetype::kCommandSummoned ||
                    arch == EffectSetting::Archetype::kSummonCreature ||
                    arch == EffectSetting::Archetype::kReanimate) {
                    return eff->caster.get();
                }
            }
        }
        return {};
    }

    TESAmmo* Actor::GetCurrentAmmo() const noexcept
    {
        auto* changes = const_cast<Actor*>(this)->GetInventoryChanges(true);
        if (!changes || !changes->entryList) {
            return nullptr;
        }
        for (auto* entry : *changes->entryList) {
            if (entry && entry->object && entry->object->Is(FormType::Ammo) && entry->IsWorn()) {
                return static_cast<TESAmmo*>(entry->object);
            }
        }
        return nullptr;
    }

    InventoryEntryData* Actor::GetEquippedEntryData(bool a_leftHand) const noexcept
    {
        auto* equipped = GetEquippedObject(a_leftHand);
        if (!equipped) {
            return nullptr;
        }
        auto* changes = const_cast<Actor*>(this)->GetInventoryChanges(true);
        if (!changes || !changes->entryList) {
            return nullptr;
        }
        for (auto* entry : *changes->entryList) {
            if (entry && entry->object == equipped && entry->IsWorn()) {
                return entry;
            }
        }
        return nullptr;
    }

    TESObjectARMO* Actor::GetWornArmor(FormID a_formID) const noexcept
    {
        auto* changes = const_cast<Actor*>(this)->GetInventoryChanges(true);
        if (!changes || !changes->entryList) {
            return nullptr;
        }
        for (auto* entry : *changes->entryList) {
            if (entry && entry->object && entry->object->formID == a_formID && entry->object->Is(FormType::Armor) && entry->IsWorn()) {
                return static_cast<TESObjectARMO*>(entry->object);
            }
        }
        return nullptr;
    }

    TESObjectARMO* Actor::GetWornArmor(BIPED_MODEL::BipedObjectSlot a_slot) const noexcept
    {
        auto* changes = const_cast<Actor*>(this)->GetInventoryChanges(true);
        if (!changes || !changes->entryList) {
            return nullptr;
        }
        for (auto* entry : *changes->entryList) {
            if (entry && entry->object && entry->object->Is(FormType::Armor) && entry->IsWorn()) {
                auto* armor = static_cast<TESObjectARMO*>(entry->object);
                if (a_slot == BIPED_MODEL::BipedObjectSlot::kNone || armor->HasPartOf(a_slot)) {
                    return armor;
                }
            }
        }
        return nullptr;
    }

    TESObjectARMO* Actor::GetSkin(BIPED_MODEL::BipedObjectSlot a_slot) const noexcept
    {
        if (a_slot != BIPED_MODEL::BipedObjectSlot::kNone) {
            if (auto* worn = GetWornArmor(a_slot)) {
                return worn;
            }
        }
        if (auto* npc = GetActorBase()) {
            if (npc->skin) {
                return npc->skin;
            }
            if (auto* r = GetRace(); r && r->skin) {
                return r->skin;
            }
        }
        return nullptr;
    }

    NiAVObject* Actor::GetHeadPartObject(BGSHeadPart::HeadPartType a_type) const noexcept
    {
        auto* faceNode = const_cast<Actor*>(this)->GetFaceNodeSkinned();
        auto* npc = GetActorBase();
        if (!faceNode || !npc) {
            return nullptr;
        }
        if (auto* part = npc->GetCurrentHeadPartByType(a_type)) {
            return faceNode->GetObjectByNameSafe(part->formEditorID.empty() ? part->fullName : BSFixedString(part->formEditorID.c_str()));
        }
        return nullptr;
    }

    // =========================================================================
    // ProcessLists, ActorValueList, Inventory, Projectile, Settings, UI
    // =========================================================================
    void ProcessLists::StopAllMagicEffects(TESObjectREFR& a_ref) noexcept
    {
        const auto targetHandle = a_ref.CreateRefHandle().native();
        ForEachMagicTempEffect([&](BSTempEffect& a_eff) {
            if (a_eff.IsKindOf(LEAddr::NiRTTI_ShaderReferenceEffect) || a_eff.IsKindOf(LEAddr::NiRTTI_ModelReferenceEffect)) {
                auto& refEff = static_cast<ReferenceEffect&>(a_eff);
                if (refEff.target.native() == targetHandle) {
                    refEff.finished = true;
                }
            }
            return BSContainer::ForEachResult::kContinue;
        });
    }

    ActorValue ActorValueList::LookupActorValueByName(const char* a_name) const noexcept
    {
        if (!a_name || !a_name[0]) {
            return ActorValue::kNone;
        }
        for (std::int32_t i = 0; i < 164; ++i) {
            if (auto* info = actorValues[i]) {
                if (info->enumName && REX::STR::IEQUALS(info->enumName, a_name)) {
                    return static_cast<ActorValue>(i);
                }
                if (REX::STR::IEQUALS(info->GetFullName(), a_name)) {
                    return static_cast<ActorValue>(i);
                }
            }
        }
        return ActorValue::kNone;
    }

    void InventoryEntryData::PoisonObject(AlchemyItem* a_poison, std::uint32_t a_count) noexcept
    {
        if (!a_poison || !a_count) {
            return;
        }
        if (extraLists) {
            for (auto* xl : *extraLists) {
                if (xl) {
                    if (auto* xp = xl->GetByType<ExtraPoison>()) {
                        xp->poison = a_poison;
                        xp->count = a_count;
                        return;
                    }
                }
            }
        }
    }

    ProjectileHandle* Projectile::LaunchSpell(ProjectileHandle* a_result, Actor* a_shooter, SpellItem* a_spell, const NiPoint3& a_origin, const ProjectileRot& a_angles) noexcept
    {
        if (!a_result || !a_shooter || !a_spell) {
            return a_result;
        }
        auto* costliest = a_spell->GetCostliestEffectItem();
        auto* projBase = (costliest && costliest->baseEffect) ? costliest->baseEffect->data.projectileBase : nullptr;
        if (!projBase) {
            return a_result;
        }
        LaunchData data{};
        data.origin = a_origin;
        data.projectileBase = projBase;
        data.shooter = a_shooter;
        data.angleX = a_angles.x;
        data.angleZ = a_angles.z;
        data.parentCell = a_shooter->GetParentCell();
        data.spell = a_spell;
        data.castingSource = MagicSystem::CastingSource::kInstant;
        return Launch(a_result, data);
    }

    ProjectileHandle* Projectile::LaunchSpell(ProjectileHandle* a_result, Actor* a_shooter, SpellItem* a_spell, MagicSystem::CastingSource a_source) noexcept
    {
        if (!a_result || !a_shooter || !a_spell) {
            return a_result;
        }
        NiPoint3 origin = a_shooter->GetPosition();
        origin.z += 96.0f;
        if (auto* root = a_shooter->GetCurrent3D()) {
            const auto* fs = FixedStrings::GetSingleton();
            BSFixedString nodeName = (a_source == MagicSystem::CastingSource::kLeftHand) ? fs->npcLMagicNode :
                                     (a_source == MagicSystem::CastingSource::kRightHand) ? fs->npcRMagicNode :
                                                                                            fs->npcHeadMagicNode;
            if (auto* node = root->GetObjectByNameSafe(nodeName)) {
                origin = node->world.translate;
            }
        }
        ProjectileRot angles{ a_shooter->GetAimAngle(), a_shooter->GetAimHeading() };
        return LaunchSpell(a_result, a_shooter, a_spell, origin, angles);
    }

    Setting* GameSettingCollection::GetSetting(const char* a_name) noexcept
    {
#ifdef PO3_PE_UNIT_TESTS
        (void)a_name;
        return nullptr;
#else
        if (!a_name || !a_name[0]) {
            return nullptr;
        }
        // Verified SKSE GameSettings.h: NiTMap<const char*, Setting*> at +0x10C
        struct NiTMapItem { NiTMapItem* next; const char* key; Setting* data; };
        struct NiTMapRaw { void* vtbl; std::uint32_t numBuckets; NiTMapItem** buckets; std::uint32_t numEntries; };
        const auto* map = reinterpret_cast<const NiTMapRaw*>(reinterpret_cast<const std::uint8_t*>(this) + 0x10C);
        if (!map->buckets || map->numBuckets == 0) {
            return nullptr;
        }
        for (std::uint32_t i = 0; i < map->numBuckets; ++i) {
            for (auto* it = map->buckets[i]; it; it = it->next) {
                if (it->key && REX::STR::IEQUALS(it->key, a_name)) {
                    return it->data;
                }
            }
        }
        return nullptr;
#endif
    }

    IMenu* UI::GetMenu(const BSFixedString& a_menuName) const noexcept
    {
#ifdef PO3_PE_UNIT_TESTS
        (void)a_menuName;
        return nullptr;
#else
        if (a_menuName.empty()) {
            return nullptr;
        }
        // Verified libSkyrim MenuManager.h: menuTable (BSTHashMap<BSFixedString, MenuTableItem>) at +0xA0
        struct Entry { BSFixedString key; IMenu* menuInstance; void* creator; Entry* next; };
        struct ScatterTable {
            std::uint32_t pad00;
            std::uint32_t capacity;
            std::uint32_t freeCount;
            std::uint32_t lastFree;
            Entry*        sentinel;
            std::uint32_t pad14;
            Entry*        entries;
        };
        const auto* tbl = reinterpret_cast<const ScatterTable*>(reinterpret_cast<const std::uint8_t*>(this) + 0xA0);
        if (!tbl->entries || tbl->capacity == 0) {
            return nullptr;
        }
        for (std::uint32_t i = 0; i < tbl->capacity; ++i) {
            const auto& e = tbl->entries[i];
            if (e.next && e.key == a_menuName) {
                return e.menuInstance;
            }
        }
        return nullptr;
#endif
    }

    void BookMenu::OpenMenuFromBaseForm(TESObjectBOOK* a_book, ExtraDataList* a_extra, TESObjectREFR* a_ref,
                                        const NiPoint3& a_pos, const NiMatrix3& a_rot, float a_scale, bool a_default) noexcept
    {
        (void)a_extra; (void)a_ref; (void)a_pos; (void)a_rot; (void)a_scale; (void)a_default;
        if (!a_book) {
            return;
        }
        // In LE, opening a book form via UIMessageQueue / activate path
        if (auto* player = PlayerCharacter::GetSingleton()) {
            a_book->Activate(player, player, 0, a_book, 1);
        }
    }

    void SleepWaitMenu::ToggleOpenMenu(bool a_isSleep) noexcept
    {
        (void)a_isSleep;
        if (auto* ui = UIMessageQueue::GetSingleton()) {
            ui->AddMessage(MENU_NAME, UI_MESSAGE_TYPE::kShow, nullptr);
        }
    }

    void TutorialMenu::OpenMenu(BGSMessage* a_message) noexcept
    {
        (void)a_message;
        if (auto* ui = UIMessageQueue::GetSingleton()) {
            ui->AddMessage(MENU_NAME, UI_MESSAGE_TYPE::kShow, nullptr);
        }
    }
}
