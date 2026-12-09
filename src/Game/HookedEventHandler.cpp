#include "Game/HookedEventHandler.h"

namespace Event
{
	// =========================================================================
	// BooksRead — native TESBookReadEvent sink on ScriptEventSourceHolder (+0xC0)
	// =========================================================================
	namespace BooksRead
	{
		class BookReadSink final :
			public REX::TSingleton<BookReadSink>,
			public RE::BSTEventSink<RE::TESBookReadEvent>
		{
		public:
			RE::BSEventNotifyControl ProcessEvent(const RE::TESBookReadEvent* a_event, RE::BSTEventSource<RE::TESBookReadEvent>*) override
			{
				if (a_event && a_event->book) {
					if (auto* base = a_event->book->GetBaseObject()) {
						if (auto* book = base->As<RE::TESObjectBOOK>()) {
							GameEventHolder::GetSingleton()->booksRead.QueueEvent(book);
						}
					}
				}
				return RE::BSEventNotifyControl::kContinue;
			}
		};

		void Install()
		{
			if (auto* holder = RE::ScriptEventSourceHolder::GetSingleton()) {
				holder->AddEventSink<RE::TESBookReadEvent>(BookReadSink::GetSingleton());
			}
			REX::INFO("Hooked Book Read (LE TESBookReadEvent sink)"sv);
		}
	}

	// =========================================================================
	// MagicEffectApply — verified LE MagicTarget::AddTarget (vtable slot 0x01)
	// =========================================================================
	namespace MagicEffectApply
	{
		struct ActorMagicTargetApply
		{
			using fn_t = bool(__thiscall*)(RE::MagicTarget*, RE::MagicTarget::AddTargetData*);

			static bool __fastcall thunk(RE::MagicTarget* a_this, void*, RE::MagicTarget::AddTargetData* a_data)
			{
				const bool hasAppliedEffect = func ? func(a_this, a_data) : false;

				if (const auto target = a_this && a_data ? a_this->GetTargetStatsObject() : nullptr; target) {
					const auto effect = a_data->effect;
					if (const auto baseEffect = effect ? effect->baseEffect : nullptr; baseEffect) {
						GameEventHolder::GetSingleton()->magicApply.QueueEvent(
							target,
							[=](const Filter::MagicEffectApply& a_filter, bool a_match) {
								return a_match == a_filter.PassesFilter(baseEffect);
							},
							a_data->caster, baseEffect, a_data->magicItem, hasAppliedEffect);
					}
				}

				return hasAppliedEffect;
			}

			static inline fn_t func{ nullptr };
		};

		struct NonActorMagicTargetApply
		{
			using fn_t = bool(__thiscall*)(RE::MagicTarget*, RE::MagicTarget::AddTargetData*);

			static bool __fastcall thunk(RE::MagicTarget* a_this, void*, RE::MagicTarget::AddTargetData* a_data)
			{
				const bool hasAppliedEffect = func ? func(a_this, a_data) : false;

				if (const auto target = a_this && a_data ? a_this->GetTargetStatsObject() : nullptr; target) {
					const auto effect = a_data->effect;
					if (const auto baseEffect = effect ? effect->baseEffect : nullptr; baseEffect) {
						GameEventHolder::GetSingleton()->magicApply.QueueEvent(
							target,
							[=](const Filter::MagicEffectApply& a_filter, bool a_match) {
								return a_match == a_filter.PassesFilter(baseEffect);
							},
							a_data->caster, baseEffect, a_data->magicItem, hasAppliedEffect);
					}
				}

				return hasAppliedEffect;
			}

			static inline fn_t func{ nullptr };
		};

		void Install()
		{
			// Actor, Character, and PlayerCharacter all share Actor::AddTarget (0x006ED250) in LE slot 0x01
			auto orig = X86Detour::WriteVTable(LEAddr::Reloc(LEAddr::Vtbl_Actor_MagicTarget), 0x01, reinterpret_cast<std::uintptr_t>(&ActorMagicTargetApply::thunk));
			ActorMagicTargetApply::func = reinterpret_cast<ActorMagicTargetApply::fn_t>(orig);
			X86Detour::WriteVTable(LEAddr::Reloc(LEAddr::Vtbl_Character_MagicTarget), 0x01, reinterpret_cast<std::uintptr_t>(&ActorMagicTargetApply::thunk));
			X86Detour::WriteVTable(LEAddr::Reloc(LEAddr::Vtbl_Player_MagicTarget), 0x01, reinterpret_cast<std::uintptr_t>(&ActorMagicTargetApply::thunk));

			auto origNonActor = X86Detour::WriteVTable(LEAddr::Reloc(LEAddr::Vtbl_NonActorMagicTarget), 0x01, reinterpret_cast<std::uintptr_t>(&NonActorMagicTargetApply::thunk));
			NonActorMagicTargetApply::func = reinterpret_cast<NonActorMagicTargetApply::fn_t>(origNonActor);

			REX::INFO("Hooked Magic Effect Apply (LE MagicTarget vtables)"sv);
		}
	}

	// =========================================================================
	// Hit (OnHit / MagicHit / WeaponHit / ProjectileHit) — native TESHitEvent sink
	// =========================================================================
	namespace Hit
	{
		class HitEventSink final :
			public REX::TSingleton<HitEventSink>,
			public RE::BSTEventSink<RE::TESHitEvent>
		{
		public:
			RE::BSEventNotifyControl ProcessEvent(const RE::TESHitEvent* a_event, RE::BSTEventSource<RE::TESHitEvent>*) override
			{
				if (!a_event) {
					return RE::BSEventNotifyControl::kContinue;
				}

				const auto aggressor = a_event->cause.get();
				const auto target = a_event->target.get();
				const auto source = RE::TESForm::LookupByID(a_event->source);
				const auto projectile = RE::TESForm::LookupByID<RE::BGSProjectile>(a_event->projectile);

				const auto powerAttack = a_event->flags.any(RE::TESHitEvent::Flag::kPowerAttack);
				const auto sneakAttack = a_event->flags.any(RE::TESHitEvent::Flag::kSneakAttack);
				const auto bashAttack = a_event->flags.any(RE::TESHitEvent::Flag::kBashAttack);
				const auto hitBlocked = a_event->flags.any(RE::TESHitEvent::Flag::kHitBlocked);

				auto* holder = GameEventHolder::GetSingleton();

				if (target) {
					holder->onHit.QueueEvent(
						target,
						[=](const Filter::Hit& a_filter, bool a_match) {
							return a_match == a_filter.PassesFilter(aggressor, source, projectile, powerAttack, sneakAttack, bashAttack, hitBlocked);
						},
						aggressor, source, projectile, powerAttack, sneakAttack, bashAttack, hitBlocked);
				}

				if (aggressor) {
					const bool isMagic = source && (source->IsMagicItem() || source->Is(RE::FormType::MagicEffect, RE::FormType::Spell, RE::FormType::Enchantment, RE::FormType::Scroll));
					if (isMagic) {
						holder->magicHit.QueueEvent(aggressor, target, source, projectile);
					} else {
						const auto hitFlags = static_cast<std::uint32_t>(a_event->flags.underlying());
						holder->weaponHit.QueueEvent(aggressor, target, source, projectile, hitFlags);
					}

					if (projectile) {
						holder->projectileHit.QueueEvent(aggressor, target, source, projectile);
					}
				}

				return RE::BSEventNotifyControl::kContinue;
			}
		};

		void Install()
		{
			if (auto* holder = RE::ScriptEventSourceHolder::GetSingleton()) {
				holder->AddEventSink<RE::TESHitEvent>(HitEventSink::GetSingleton());
			}
			REX::INFO("Hooked Hit / MagicHit / WeaponHit / ProjectileHit (LE TESHitEvent sink)"sv);
		}
	}

	// =========================================================================
	// FallLongDistance — verified LE Actor MoveFinishSink vtable (slot 0x01)
	// =========================================================================
	namespace FallLongDistance
	{
		struct MoveFinishHook
		{
			using fn_t = RE::BSEventNotifyControl(__thiscall*)(RE::BSTEventSink<RE::bhkCharacterMoveFinishEvent>*, const RE::bhkCharacterMoveFinishEvent*, RE::BSTEventSource<RE::bhkCharacterMoveFinishEvent>*);

			static RE::BSEventNotifyControl __fastcall thunk(
				RE::BSTEventSink<RE::bhkCharacterMoveFinishEvent>* a_this,
				void*,
				const RE::bhkCharacterMoveFinishEvent* a_event,
				RE::BSTEventSource<RE::bhkCharacterMoveFinishEvent>* a_source)
			{
				// Verified Actor.h: BSTEventSink<bhkCharacterMoveFinishEvent> is at offset +0x74 inside Actor
				auto* actor = reinterpret_cast<RE::Actor*>(reinterpret_cast<std::uintptr_t>(a_this) - 0x74);
				const float preHealth = actor ? actor->GetActorValue(RE::ActorValue::kHealth) : 0.0f;
				const auto  result = func ? func(a_this, a_event, a_source) : RE::BSEventNotifyControl::kContinue;
				if (actor) {
					const float postHealth = actor->GetActorValue(RE::ActorValue::kHealth);
					const float damage = preHealth - postHealth;
					if (damage > 0.0f) {
						GameEventHolder::GetSingleton()->actorFallLongDistance.QueueEvent(actor, 0.0f, damage);
					}
				}
				return result;
			}

			static inline fn_t func{ nullptr };
		};

		void Install()
		{
			auto orig = X86Detour::WriteVTable(LEAddr::Reloc(LEAddr::Vtbl_Actor_MoveFinishSink), 0x01, reinterpret_cast<std::uintptr_t>(&MoveFinishHook::thunk));
			MoveFinishHook::func = reinterpret_cast<MoveFinishHook::fn_t>(orig);
			X86Detour::WriteVTable(LEAddr::Reloc(LEAddr::Vtbl_Character_MoveFinishSink), 0x01, reinterpret_cast<std::uintptr_t>(&MoveFinishHook::thunk));
			X86Detour::WriteVTable(LEAddr::Reloc(LEAddr::Vtbl_Player_MoveFinishSink), 0x01, reinterpret_cast<std::uintptr_t>(&MoveFinishHook::thunk));
			REX::INFO("Hooked Fall Damage (LE MoveFinishSink vtables)"sv);
		}
	}

	// =========================================================================
	// FastTravel — verified LE FastTravelConfirmCallback vtable (slot 0x01)
	// =========================================================================
	namespace FastTravel
	{
		template <class T>
		RE::TESObjectREFR* GetMapMarkerFromObject(RE::TESObjectREFR* a_refr)
		{
			if (const auto marker = a_refr ? a_refr->extraList.GetByType<RE::ExtraMapMarker>() : nullptr) {
				if (marker->mapData) {
					return a_refr;
				}
			}
			return nullptr;
		}

		RE::TESObjectREFR* GetMapMarkerObject(const RE::NiPointer<RE::TESObjectREFR>& a_refr)
		{
			return GetMapMarkerFromObject<RE::TESObjectREFR>(a_refr.get());
		}

		RE::TESObjectREFR* GetMapMarkerObject(const RE::FormID a_formID)
		{
			auto* refr = RE::TESForm::LookupByID<RE::TESObjectREFR>(a_formID);
			return GetMapMarkerFromObject<RE::FormID>(refr);
		}

		RE::TESObjectREFR* GetMapMarkerObject(const char* a_name)
		{
			if (!a_name || !a_name[0]) {
				return nullptr;
			}
			RE::TESObjectREFR* found = nullptr;
			if (auto* tes = RE::TES::GetSingleton()) {
				tes->ForEachReference([&](RE::TESObjectREFR& a_ref) {
					if (const auto marker = a_ref.extraList.GetByType<RE::ExtraMapMarker>(); marker && marker->mapData) {
						if (REX::STR::IEQUALS(marker->mapData->locationName.GetFullName(), a_name)) {
							found = &a_ref;
							return RE::BSContainer::ForEachResult::kStop;
						}
					}
					return RE::BSContainer::ForEachResult::kContinue;
				});
			}
			return found;
		}

		struct ChangeFastTravelTarget
		{
			using fn_t = void(__thiscall*)(RE::FastTravelConfirmCallback*, std::uint8_t);

			static void __fastcall thunk(RE::FastTravelConfirmCallback* a_this, void*, std::uint8_t a_message)
			{
				if (a_message == static_cast<std::uint8_t>(1) && a_this && a_this->mapMenu) {
					const auto refr = GetMapMarkerObject(a_this->mapMenu->mapMarker.get());
					GameEventHolder::GetSingleton()->fastTravelConfirmed.QueueEvent(refr);
				}

				if (disableFastTravel) {
					REX::DEBUG("Fast Travel is disabled; cancelling trip");
					if (func) {
						func(a_this, static_cast<std::uint8_t>(0));
					}
					if (auto* ui = RE::UIMessageQueue::GetSingleton()) {
						ui->AddMessage(RE::MapMenu::MENU_NAME, RE::UI_MESSAGE_TYPE::kHide, nullptr);
					}
					return;
				}

				const auto start = std::chrono::steady_clock::now();
				while (defaultTimeout > 0.0f) {
					std::chrono::duration<float> elapsed_seconds = std::chrono::steady_clock::now() - start;
					if (newDestination || elapsed_seconds.count() > defaultTimeout) {
						break;
					}
					std::this_thread::sleep_for(std::chrono::milliseconds(1));
				}

				if (a_this && a_this->mapMenu && newDestination) {
					a_this->mapMenu->mapMarker.reset();
					a_this->mapMenu->mapMarker = RE::ObjectRefHandle(newDestination);
				}

				if (func) {
					func(a_this, a_message);
				}
			}

			static inline fn_t               func{ nullptr };
			static inline RE::TESObjectREFR* newDestination{ nullptr };
			static inline float              defaultTimeout{ 0.0f };
			static inline bool               disableFastTravel{ false };
		};

		bool SetFastTravelDisabled(const bool a_disable)
		{
			ChangeFastTravelTarget::disableFastTravel = a_disable;
			return ChangeFastTravelTarget::disableFastTravel;
		}

		float SetFastTravelWaitTimeout(const float a_timeout)
		{
			ChangeFastTravelTarget::defaultTimeout = a_timeout;
			return ChangeFastTravelTarget::defaultTimeout;
		}

		bool SetFastTravelTarget(RE::TESObjectREFR* a_refr)
		{
			ChangeFastTravelTarget::newDestination = a_refr;
			return ChangeFastTravelTarget::newDestination != nullptr;
		}

		bool SetFastTravelTarget(const char* a_name)
		{
			return SetFastTravelTarget(GetMapMarkerObject(a_name));
		}

		bool SetFastTravelTarget(const RE::FormID a_formID)
		{
			return SetFastTravelTarget(GetMapMarkerObject(a_formID));
		}

		void Install()
		{
			stl::write_vfunc<RE::FastTravelConfirmCallback, 0x01, ChangeFastTravelTarget>();
			REX::INFO("Hooked Fast Travel Confirm (LE FastTravelConfirmCallback vtable)"sv);
		}
	}

	// =========================================================================
	// ItemCrafted — verified LE ItemCrafted story event source (0x01B3E7F4)
	// =========================================================================
	namespace ItemCrafted
	{
		class ItemCraftedSink final :
			public REX::TSingleton<ItemCraftedSink>,
			public RE::BSTEventSink<RE::ItemCraftedEvent::Event>
		{
		public:
			RE::BSEventNotifyControl ProcessEvent(const RE::ItemCraftedEvent::Event* a_event, RE::BSTEventSource<RE::ItemCraftedEvent::Event>*) override
			{
				if (a_event && a_event->item) {
					auto* player = RE::PlayerCharacter::GetSingleton();
					auto* loc = player ? player->GetCurrentLocation() : nullptr;
					GameEventHolder::GetSingleton()->itemCrafted.QueueEvent(player, loc, a_event->item);
				}
				return RE::BSEventNotifyControl::kContinue;
			}
		};

		void Install()
		{
			if (auto* src = RE::ItemCraftedEvent::GetEventSource()) {
				src->AddEventSink<RE::ItemCraftedEvent::Event>(ItemCraftedSink::GetSingleton());
			}
			REX::INFO("Hooked Item Crafted (LE ItemCrafted story event sink)"sv);
		}
	}

	// =========================================================================
	// ObjectPoisoned — verified LE PoisonedWeapon story event source (0x01B39CC4)
	// =========================================================================
	namespace ObjectPoisoned
	{
		class PoisonedWeaponSink final :
			public REX::TSingleton<PoisonedWeaponSink>,
			public RE::BSTEventSink<RE::PoisonedWeaponEvent::Event>
		{
		public:
			RE::BSEventNotifyControl ProcessEvent(const RE::PoisonedWeaponEvent::Event*, RE::BSTEventSource<RE::PoisonedWeaponEvent::Event>*) override
			{
				if (auto* player = RE::PlayerCharacter::GetSingleton()) {
					auto* weapon = player->GetEquippedObject(false);
					if (!weapon) {
						weapon = player->GetEquippedObject(true);
					}
					if (weapon) {
						GameEventHolder::GetSingleton()->objectPoisoned.QueueEvent(weapon, player->pendingPoison, 1u);
					}
				}
				return RE::BSEventNotifyControl::kContinue;
			}
		};

		void Install()
		{
			if (auto* src = RE::PoisonedWeaponEvent::GetEventSource()) {
				src->AddEventSink<RE::PoisonedWeaponEvent::Event>(PoisonedWeaponSink::GetSingleton());
			}
			REX::INFO("Hooked Poison Object (LE PoisonedWeapon story event sink)"sv);
		}
	}

	// =========================================================================
	// Reanimate — verified LE ReanimateEffect vtable (0x010C9BDC, slots 0x14/0x15)
	// =========================================================================
	namespace Reanimate
	{
		struct Start
		{
			using fn_t = void(__thiscall*)(RE::ReanimateEffect*);

			static void __fastcall thunk(RE::ReanimateEffect* a_this, void*)
			{
				if (func) {
					func(a_this);
				}

				if (a_this && a_this->flags.none(RE::ActiveEffect::Flag::kDispelled)) {
					const auto zombiePtr = a_this->commandedActor.get();
					const auto zombie = zombiePtr.get();
					if (!zombie) {
						return;
					}

					if (zombie->boolBits.all(RE::Actor::BOOL_BITS::kParalyzed)) {
						const auto root = zombie->Get3D(false);
						const auto charController = zombie->GetCharController();
						if (root && charController) {
							zombie->boolBits.reset(RE::Actor::BOOL_BITS::kParalyzed);
							root->UpdateRigidConstraints(false);
							RE::CFilter filterInfo;
							charController->GetCollisionFilterInfo(filterInfo);
							root->SetCollisionLayerAndGroup(RE::COL_LAYER::kDeadBip, filterInfo.GetSystemGroup());
						}
					}

					if (const auto caster = a_this->caster.get()) {
						GameEventHolder::GetSingleton()->actorReanimateStart.QueueEvent(zombie, caster.get());
					}
				}
			}

			static inline fn_t func{ nullptr };
		};

		struct Stop
		{
			using fn_t = void(__thiscall*)(RE::ReanimateEffect*);

			static void __fastcall thunk(RE::ReanimateEffect* a_this, void*)
			{
				if (a_this) {
					const auto zombiePtr = a_this->commandedActor.get();
					const auto caster = a_this->caster.get();
					if (zombiePtr && caster) {
						GameEventHolder::GetSingleton()->actorReanimateStop.QueueEvent(zombiePtr.get(), caster.get());
					}
				}

				if (func) {
					func(a_this);
				}
			}

			static inline fn_t func{ nullptr };
		};

		void Install()
		{
			stl::write_vfunc<RE::ReanimateEffect, 0x14, Start>();
			stl::write_vfunc<RE::ReanimateEffect, 0x15, Stop>();

			REX::INFO("Hooked Actor Reanimate Start/Stop (LE ReanimateEffect vtable)"sv);
		}
	}

	// =========================================================================
	// Resurrect — verified LE Character::Resurrect (vtable 0x010D16D4, slot 0xAA)
	// =========================================================================
	namespace Resurrect
	{
		struct ResurrectHook
		{
			using fn_t = void(__thiscall*)(RE::Character*, bool, bool);

			static void __fastcall thunk(RE::Character* a_this, void*, bool a_resetInventory, bool a_attach3D)
			{
				if (func) {
					func(a_this, a_resetInventory, a_attach3D);
				}
				if (a_this) {
					GameEventHolder::GetSingleton()->actorResurrect.QueueEvent(a_this, a_resetInventory);
				}
			}

			static inline fn_t func{ nullptr };
		};

		void Install()
		{
			// Verified libSkyrim/Actor.h:722 -> Actor/Character::Resurrect is slot 0xAA (0x006DB0A0) in LE
			stl::write_vfunc<RE::Character, 0xAA, ResurrectHook>();
			REX::INFO("Hooked Actor Resurrect (LE Character vtable slot 0xAA)"sv);
		}
	}

	// =========================================================================
	// Weather — verified LE Sky::Update (0x00595B80) via auto-length prologue detour
	// =========================================================================
	namespace Weather
	{
		struct SkyUpdate
		{
			using fn_t = void(__thiscall*)(RE::Sky*, float);

			static void __fastcall thunk(RE::Sky* a_this, void*, float a_delta)
			{
				if (func) {
					func(a_this, a_delta);
				}
				if (a_this && a_this->currentWeather != lastSeenWeather) {
					auto* prev = lastSeenWeather ? lastSeenWeather : a_this->lastWeather;
					lastSeenWeather = a_this->currentWeather;
					if (lastSeenWeather) {
						GameEventHolder::GetSingleton()->weatherChange.QueueEvent(prev, lastSeenWeather);
					}
				}
			}

			static inline fn_t            func{ nullptr };
			static inline RE::TESWeather* lastSeenWeather{ nullptr };
		};

		void Install()
		{
			stl::hook_function_prologue_auto<SkyUpdate>(LEAddr::Reloc(LEAddr::Fn_Sky_Update));
			REX::INFO("Hooked Weather Change (LE Sky::Update 0x00595B80)"sv);
		}
	}

	void RegisterHookEvents()
	{
		REX::INFO("{:*^30}", "HOOKED EVENTS"sv);

		BooksRead::Install();
		FallLongDistance::Install();
		ItemCrafted::Install();
		ObjectPoisoned::Install();
		Resurrect::Install();
		Reanimate::Install();
		Weather::Install();

		MagicEffectApply::Install();
		Hit::Install();
		FastTravel::Install();
	}
}
