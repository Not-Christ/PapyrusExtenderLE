#include "Papyrus/Util/Inventory.h"

namespace INV
{
	bool can_be_taken(const RE::InventoryEntryData* a_entry, bool a_noEquipped, bool a_noFavourited, bool a_noQuestItem)
	{
		if (!a_entry) {
			return false;
		}
		if (a_noEquipped && a_entry->IsWorn()) {
			return false;
		}
		if (a_noFavourited && a_entry->IsFavorited()) {
			return false;
		}
		if (a_noQuestItem && a_entry->IsQuestObject()) {
			return false;
		}
		return true;
	}

	RE::ExtraPoison* get_equipped_weapon_poison_data(const RE::Actor* a_actor, bool a_leftHand)
	{
		if (const auto equippedEntryData = a_actor->GetEquippedEntryData(a_leftHand); equippedEntryData) {
			if (equippedEntryData->extraLists) {
				for (const auto& xList : *equippedEntryData->extraLists) {
					if (xList) {
						if (const auto xPoison = xList->GetByType<RE::ExtraPoison>(); xPoison) {
							return xPoison;
						}
					}
				}
			}
		}

		return nullptr;
	}

	RE::ExtraDataList* get_hotkey_extralist(RE::InventoryEntryData* a_changes)
	{
		if (a_changes->extraLists) {
			for (const auto& xList : *a_changes->extraLists) {
				if (xList && xList->HasType<RE::ExtraHotkey>()) {
					return xList;
				}
			}
		}
		return nullptr;
	}

	void remove_item(RE::TESObjectREFR* a_ref, RE::TESBoundObject* a_item, std::uint32_t a_count, bool a_silent, RE::TESObjectREFR* a_otherContainer, StackID a_stackID, VM* a_vm)
	{
#ifndef PO3_PE_UNIT_TESTS
		using fn_t = void(__cdecl*)(VM*, StackID, RE::TESObjectREFR*, RE::TESForm*, std::int32_t, bool, RE::TESObjectREFR*);
		const auto func = reinterpret_cast<fn_t>(LEAddr::Reloc(LEAddr::Fn_Papyrus_ObjRef_RemoveItem));
		func(a_vm, a_stackID, a_ref, a_item, static_cast<std::int32_t>(a_count), a_silent, a_otherContainer);
#else
		(void)a_ref;
		(void)a_item;
		(void)a_count;
		(void)a_silent;
		(void)a_otherContainer;
		(void)a_stackID;
		(void)a_vm;
#endif
	}
}
