#include "Game/Manager.h"
#include "Papyrus/Manager.h"
#include "Serialization/Manager.h"

namespace
{
	void OnInit(SKSE::MessagingInterface::Message* a_msg)
	{
		if (!a_msg) {
			return;
		}
		switch (a_msg->type) {
		case SKSE::MessagingInterface::kPostPostLoad:
			{
				REX::INFO("{:*^30}", "POSTLOAD API"sv);
				DescriptionFrameworkAPI::GetDescriptionFrameworkInterface001();
				REX::INFO("Description Framework installed: {}", g_DescriptionFrameworkInterface != nullptr);
			}
			break;
		case SKSE::MessagingInterface::kDataLoaded:
			{
				Game::Register();
				Serialization::Manager::Register();
			}
			break;
		default:
			break;
		}
	}
}

extern "C" DLLEXPORT bool SKSEPlugin_Query(const SKSE::QueryInterface* a_skse, SKSE::PluginInfo* a_info)
{
	if (!a_skse || !a_info) {
		return false;
	}

	a_info->infoVersion = SKSE::PluginInfo::kVersion;
	a_info->name = "powerofthree's Papyrus Extender";
	a_info->version = Version::MAJOR;

	if (a_skse->isEditor != 0) {
		return false;
	}

	if (a_skse->runtimeVersion != SKSE::kRuntimeVersion_LE_1_9_32_0) {
		return false;
	}

	return true;
}

extern "C" DLLEXPORT bool SKSEPlugin_Load(const SKSE::LoadInterface* a_skse)
{
	if (!SKSE::Init(a_skse, Version::PROJECT.data())) {
		return false;
	}

	REX::INFO("{} v{} loaded for Skyrim LE 1.9.32.0", Version::PROJECT, Version::NAME);

	if (const auto* papyrus = SKSE::GetPapyrusInterface()) {
		papyrus->Register(Papyrus::Bind);
	}

	if (const auto* serialization = SKSE::GetSerializationInterface()) {
		serialization->SetUniqueID(Serialization::kPapyrusExtender);
		serialization->SetSaveCallback(Serialization::SaveCallback);
		serialization->SetLoadCallback(Serialization::LoadCallback);
		serialization->SetRevertCallback(Serialization::RevertCallback);
		serialization->SetFormDeleteCallback(Serialization::FormDeleteCallback);
	}

	if (const auto* messaging = SKSE::GetMessagingInterface()) {
		messaging->RegisterListener(OnInit);
	}

	return true;
}

extern "C" DLLEXPORT const char* APIENTRY GetPluginVersion()
{
	return Version::NAME.data();
}
