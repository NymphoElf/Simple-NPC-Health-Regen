#include "Regen.h"

#include "Core.h"
#include "Logger.h"
#include "ModIntegration.h"

#include "Config.h"

void SetHealRate(RE::Actor* akActor) {
	RE::TESRace* akRace = akActor->GetRace();

	float HealRate = 0.7f;

	if (!akRace) {
		Logger::Log("<Regen> [SetHealRate] ERROR: Actor Race returned NULL!", Logger::Core, Logger::Error);
		HealRate = 0.0f;
	}
	else if (Config::OverrideRegenValues) {
		if (akRace == Core::DefaultRaces[Core::Altmer] || akRace == Core::DefaultRaces[Core::AltmerVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Altmer] || akRace == UBE::UBERaces[UBE::AltmerVampire]))
			) {
			HealRate = Config::RaceHealthOverrides[Config::Altmer];
		}
		else if (akRace == Core::DefaultRaces[Core::Argonian] || akRace == Core::DefaultRaces[Core::ArgonianVampire]) {
			HealRate = Config::RaceHealthOverrides[Config::Argonian];
		}
		else if (akRace == Core::DefaultRaces[Core::Bosmer] || akRace == Core::DefaultRaces[Core::BosmerVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Bosmer] || akRace == UBE::UBERaces[UBE::BosmerVampire]))
			) {
			HealRate = Config::RaceHealthOverrides[Config::Bosmer];
		}
		else if (akRace == Core::DefaultRaces[Core::Breton] || akRace == Core::DefaultRaces[Core::BretonVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Breton] || akRace == UBE::UBERaces[UBE::BretonVampire]))
			) {
			HealRate = Config::RaceHealthOverrides[Config::Breton];
		}
		else if (akRace == Core::DefaultRaces[Core::Dunmer] || akRace == Core::DefaultRaces[Core::DunmerVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Dunmer] || akRace == UBE::UBERaces[UBE::DunmerVampire]))
			) {
			HealRate = Config::RaceHealthOverrides[Config::Dunmer];
		}
		else if (akRace == Core::DefaultRaces[Core::Imperial] || akRace == Core::DefaultRaces[Core::ImperialVampire]) {
			HealRate = Config::RaceHealthOverrides[Config::Imperial];
		}
		else if (akRace == Core::DefaultRaces[Core::Khajiit] || akRace == Core::DefaultRaces[Core::KhajiitVampire]) {
			HealRate = Config::RaceHealthOverrides[Config::Khajiit];
		}
		else if (akRace == Core::DefaultRaces[Core::Nord] || akRace == Core::DefaultRaces[Core::NordVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Nord] || akRace == UBE::UBERaces[UBE::NordVampire]))
			) {
			HealRate = Config::RaceHealthOverrides[Config::Nord];
		}
		else if (akRace == Core::DefaultRaces[Core::Orsimer] || akRace == Core::DefaultRaces[Core::OrsimerVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Orsimer] || akRace == UBE::UBERaces[UBE::OrsimerVampire]))
			) {
			HealRate = Config::RaceHealthOverrides[Config::Orsimer];
		}
		else if (akRace == Core::DefaultRaces[Core::Redguard] || akRace == Core::DefaultRaces[Core::RedguardVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Redguard] || akRace == UBE::UBERaces[UBE::RedguardVampire]))
			) {
			HealRate = Config::RaceHealthOverrides[Config::Redguard];
		}
	}
	else if (InstalledMods::SkyrimRedone) {
		if (akRace == Core::DefaultRaces[Core::Altmer] || akRace == Core::DefaultRaces[Core::AltmerVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Altmer] || akRace == UBE::UBERaces[UBE::AltmerVampire]))
			) {
			HealRate = 0.5f;
		}
		else if (akRace == Core::DefaultRaces[Core::Argonian] || akRace == Core::DefaultRaces[Core::ArgonianVampire]) {
			HealRate = 0.75f;
		}
		else if (akRace == Core::DefaultRaces[Core::Bosmer] || akRace == Core::DefaultRaces[Core::BosmerVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Bosmer] || akRace == UBE::UBERaces[UBE::BosmerVampire]))
			) {
			HealRate = 0.85f;
		}
		else if (akRace == Core::DefaultRaces[Core::Breton] || akRace == Core::DefaultRaces[Core::BretonVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Breton] || akRace == UBE::UBERaces[UBE::BretonVampire]))
			) {
			HealRate = 0.6f;
		}
		else if (akRace == Core::DefaultRaces[Core::Dunmer] || akRace == Core::DefaultRaces[Core::DunmerVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Dunmer] || akRace == UBE::UBERaces[UBE::DunmerVampire]))
			) {
			HealRate = 0.65f;
		}
		else if (akRace == Core::DefaultRaces[Core::Khajiit] || akRace == Core::DefaultRaces[Core::KhajiitVampire]) {
			HealRate = 0.55f;
		}
		else if (akRace == Core::DefaultRaces[Core::Nord] || akRace == Core::DefaultRaces[Core::NordVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Nord] || akRace == UBE::UBERaces[UBE::NordVampire]))
			) {
			HealRate = 0.75f;
		}
		else if (akRace == Core::DefaultRaces[Core::Orsimer] || akRace == Core::DefaultRaces[Core::OrsimerVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Orsimer] || akRace == UBE::UBERaces[UBE::OrsimerVampire]))
			) {
			HealRate = 1.0f;
		}
		else if (akRace == Core::DefaultRaces[Core::Redguard] || akRace == Core::DefaultRaces[Core::RedguardVampire]
			|| (InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Redguard] || akRace == UBE::UBERaces[UBE::RedguardVampire]))
			) {
			HealRate = 0.75f;
		}
	}

	Logger::Log("<Regen> [SetHealRate] Heal Rate set to " + std::to_string(HealRate), Logger::Debug, Logger::Info);

	akActor->AsActorValueOwner()->SetBaseActorValue(RE::ActorValue::kHealRate, HealRate);
	akActor->AsActorValueOwner()->SetActorValue(RE::ActorValue::kHealRate, HealRate);
}

void RemoveHealRate(RE::Actor* akActor) {
	akActor->AsActorValueOwner()->SetBaseActorValue(RE::ActorValue::kHealRate, 0.0f);
	akActor->AsActorValueOwner()->SetActorValue(RE::ActorValue::kHealRate, 0.0f);

	Logger::Log("<Regen> [RemoveHealRate] Heal Rate removed", Logger::Debug, Logger::Info);
}

/* - This did't work like I thought it would
void TestNextFormID() {
	const RE::TESFile* ThisPlugin;

	ThisPlugin = Core::DataHandler->LookupLoadedModByIndex(0);

	RE::FormID CurrentFormID = ThisPlugin->nextFormID;

	while (CurrentFormID) {
		Logger::Log("<Regen> [TestNextFormID] The Next Form ID is " + std::format("{:08x}", CurrentFormID), Logger::Debug, Logger::Info);
		CurrentFormID = ThisPlugin->nextFormID;
	}

	Logger::Log("<Regen> [TestNextFormID] No more Form IDs", Logger::Debug, Logger::Info);
}*/

void SetAllActorHealRates() {
	UINT8 FullPlugins = Core::DataHandler->GetLoadedModCount();
	UINT16 LightPlugins = Core::DataHandler->GetLoadedLightModCount();

	const RE::TESFile* ThisPlugin;

	for (UINT8 PluginIndex = 0; PluginIndex < FullPlugins; ++PluginIndex) {
		ThisPlugin = Core::DataHandler->LookupLoadedModByIndex(PluginIndex);

		Logger::Log("<Regen> [SetAllActorHealRates] Full Plugin Name = " + std::string(ThisPlugin->GetFilename()), Logger::Core, Logger::Info);

		UINT32 StartingIndex = PluginIndex << 24;
		for (UINT32 FormIndex = StartingIndex; FormIndex < StartingIndex + 0x00FFFFFF; ++FormIndex) {
			RE::Actor* ThisActor = RE::TESForm::LookupByID<RE::Actor>(FormIndex);

			if (!ThisActor || ThisActor == Core::Player) {
				continue;
			}

			Logger::Log("<Regen> [SetAllActorHealRates] Found Actor " + LogActorData(ThisActor), Logger::Core, Logger::Info);

			if (!Config::Uninstall) {
				SetHealRate(ThisActor);
			}
			else {
				RemoveHealRate(ThisActor);
			}
		}
	}

	for (UINT16 PluginIndex = 0; PluginIndex < LightPlugins; ++PluginIndex) {
		ThisPlugin = Core::DataHandler->LookupLoadedLightModByIndex(PluginIndex);

		Logger::Log("<Regen> [SetAllActorHealRates] Light Plugin Name = " + std::string(ThisPlugin->GetFilename()), Logger::Core, Logger::Info);

		UINT32 FormCount = ThisPlugin->formCount;
		Logger::Log("<Regen> [SetAllActorHealRates] Form Count = " + std::to_string(FormCount), Logger::Core, Logger::Info);

		UINT32 StartingIndex = (0xFE << 24) + (PluginIndex << 12);
		Logger::Log("<Regen> [SetAllActorHealRates] Starting Index = " + std::format("{:08X}", StartingIndex), Logger::Core, Logger::Info);
		for (UINT32 FormIndex = StartingIndex; FormIndex < StartingIndex + 0x00000FFF; ++FormIndex) {
			RE::Actor* ThisActor = RE::TESForm::LookupByID<RE::Actor>(FormIndex);

			if (!ThisActor || ThisActor == Core::Player) {
				continue;
			}

			Logger::Log("<Regen> [SetAllActorHealRates] Found Actor " + LogActorData(ThisActor), Logger::Core, Logger::Info);

			if (!Config::Uninstall) {
				SetHealRate(ThisActor);
			}
			else {
				RemoveHealRate(ThisActor);
			}
		}
	}
}