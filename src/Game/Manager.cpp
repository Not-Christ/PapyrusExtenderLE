#include "Game/Manager.h"

#include "Game/EventHandler.h"
#include "Serialization/Manager.h"

namespace Game
{
	void Register()
	{
		Event::Register();
		DETECTION::Register();
	}
}

namespace DETECTION
{
	struct GetDetectionLevelHook
	{
		using fn_t = std::int32_t(__thiscall*)(RE::Actor*, RE::Actor*, std::uint32_t);

		static std::int32_t __fastcall thunk(RE::Actor* a_source, void*, RE::Actor* a_target, std::uint32_t a_flag)
		{
			auto* serializeMgr = Serialization::Manager::GetSingleton();
			auto& sourceManager = serializeMgr->detectionSources;
			auto& targetManager = serializeMgr->detectionTargets;

			if ((a_source && sourceManager.Contains(a_source, Serialization::DETECTION::kHide)) ||
			    (a_target && targetManager.Contains(a_target, Serialization::DETECTION::kHide))) {
				return -1000;
			}

			const auto result = func ? func(a_source, a_target, a_flag) : -1000;

			if ((a_source && sourceManager.Contains(a_source, Serialization::DETECTION::kAlert)) ||
			    (a_target && targetManager.Contains(a_target, Serialization::DETECTION::kAlert))) {
				return 1000;
			}

			return result;
		}

		static inline fn_t func{ nullptr };
	};

	void Register()
	{
		stl::hook_function_prologue_auto<GetDetectionLevelHook>(LEAddr::Reloc(LEAddr::Fn_Actor_GetDetectionLevel));
		REX::INFO("Installed LE detection hook (Actor::GetDetectionLevel 0x006AE830)"sv);
	}
}
