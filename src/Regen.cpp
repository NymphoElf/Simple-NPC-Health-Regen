#include "Regen.h"

#include "Core.h"
#include "Logger.h"
#include "ModIntegration.h"

#include "Config.h"

void SetAnimalHealRate(RE::Actor* akActor, float HealRate) {
	Logger::Log("<Regen> [SetAnimalHealRate] Heal Rate set to " + std::to_string(HealRate), Logger::Core, Logger::Info);

	akActor->AsActorValueOwner()->SetBaseActorValue(RE::ActorValue::kHealRate, HealRate);
	akActor->AsActorValueOwner()->SetActorValue(RE::ActorValue::kHealRate, HealRate);
}

void SetUndeadHealRate(RE::Actor* akActor, float HealRate) {
	Logger::Log("<Regen> [SetUndeadHealRate] Heal Rate set to " + std::to_string(HealRate), Logger::Core, Logger::Info);

	akActor->AsActorValueOwner()->SetBaseActorValue(RE::ActorValue::kHealRate, HealRate);
	akActor->AsActorValueOwner()->SetActorValue(RE::ActorValue::kHealRate, HealRate);
}

void SetDaedraHealRate(RE::Actor* akActor, float HealRate) {
	Logger::Log("<Regen> [SetDaedraHealRate] Heal Rate set to " + std::to_string(HealRate), Logger::Core, Logger::Info);

	akActor->AsActorValueOwner()->SetBaseActorValue(RE::ActorValue::kHealRate, HealRate);
	akActor->AsActorValueOwner()->SetActorValue(RE::ActorValue::kHealRate, HealRate);
}

void SetHumanoidHealRate(RE::Actor* akActor) {
	RE::TESRace* akRace = akActor->GetRace();

	float HealRate = 0.7f;

	if (!akRace) {
		Logger::Log("<Regen> [SetHumanoidHealRate] ERROR: Actor Race returned NULL!", Logger::Core, Logger::Error);
		return;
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
		else if (akRace == Core::DefaultRaces[Core::Imperial] || akRace == Core::DefaultRaces[Core::ImperialVampire] ||
			(InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Imperial] || akRace == UBE::UBERaces[UBE::ImperialVampire]))) {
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
		else {
			Logger::Log("<Regen> [SetHumanoidHealRate] WARNING: Unrecognized Actor Race " + LogFormData(akRace), Logger::Core, Logger::Warning);
			return;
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
		else if (akRace == Core::DefaultRaces[Core::Imperial] || akRace == Core::DefaultRaces[Core::ImperialVampire] ||
			(InstalledMods::UBE && (akRace == UBE::UBERaces[UBE::Imperial] || akRace == UBE::UBERaces[UBE::ImperialVampire]))) {
			HealRate = 0.7f;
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
		else {
			Logger::Log("<Regen> [SetHumanoidHealRate] WARNING: Unrecognized Actor Race " + LogFormData(akRace), Logger::Core, Logger::Warning);
			return;
		}
	}
	else {
		bool PlayableRaceFound = false;
		for (UINT8 Index = 0; Index < Core::TotalDefaultRaces; ++Index) {
			if (akRace == Core::DefaultRaces[Index]) {
				PlayableRaceFound = true;
				break;
			}
		}

		if (!PlayableRaceFound && InstalledMods::UBE) {
			for (UINT8 Index = 0; Index < UBE::TotalUBERaces; ++Index) {
				if (akRace == UBE::UBERaces[Index]) {
					PlayableRaceFound = true;
					break;
				}
			}
		}

		if (!PlayableRaceFound) {
			Logger::Log("<Regen> [SetHumanoidHealRate] WARNING: Unrecognized Actor Race " + LogFormData(akRace), Logger::Core, Logger::Warning);
			return;
		}
	}

	Logger::Log("<Regen> [SetHumanoidHealRate] Heal Rate set to " + std::to_string(HealRate), Logger::Core, Logger::Info);

	akActor->AsActorValueOwner()->SetBaseActorValue(RE::ActorValue::kHealRate, HealRate);
	akActor->AsActorValueOwner()->SetActorValue(RE::ActorValue::kHealRate, HealRate);
}

void RemoveHealRate(RE::Actor* akActor) {
	akActor->AsActorValueOwner()->SetBaseActorValue(RE::ActorValue::kHealRate, 0.0f);
	akActor->AsActorValueOwner()->SetActorValue(RE::ActorValue::kHealRate, 0.0f);

	Logger::Log("<Regen> [RemoveHealRate] Heal Rate removed", Logger::Core, Logger::Info);
}

void SetAllActorHealRates() {
	std::vector<RE::Actor*> Actors;

	const auto& [forms, lock] = RE::TESForm::GetAllForms();

	const RE::BSReadLockGuard guard{ lock };

	if (!forms) {
		return;
	}

	for (const auto& [id, form] : *forms) {
		auto* actor = form ? form->As<RE::Actor>() : nullptr;
		if (actor && !actor->IsPlayerRef() && !actor->HasKeyword(Core::ActorType_Dragon) && !actor->HasKeyword(Core::ActorType_Dwarven)) {
			Actors.push_back(actor);
		}
	}

	for (UINT32 Index = 0; Index < Actors.size(); ++Index) {
		Logger::Log("<Regen> [SetAllActorHealRates] Actor Form is " + LogActorData(Actors[Index]), Logger::Core, Logger::Info);
		Logger::Log("<Regen> [SetAllActorHealRates] Base Actor Form is " + LogFormData(Actors[Index]->GetActorBase()), Logger::Core, Logger::Info);
		
		if (!Config::Uninstall) {
			if (Actors[Index]->HasKeyword(Core::ActorType_Animal) && Config::AnimalUpdateNeeded) {
				Config::IncludeAnimals ? SetAnimalHealRate(Actors[Index], Config::AnimalHealRate) : RemoveHealRate(Actors[Index]);
			}
			else if (Actors[Index]->HasKeyword(Core::ActorType_Undead) && Config::UndeadUpdateNeeded) {
				Config::IncludeUndead ? SetUndeadHealRate(Actors[Index], Config::UndeadHealRate) : RemoveHealRate(Actors[Index]);
			}
			else if (Actors[Index]->HasKeyword(Core::ActorType_Daedra) && Config::DaedraUpdateNeeded) {
				Config::IncludeDaedra ? SetDaedraHealRate(Actors[Index], Config::DaedraHealRate) : RemoveHealRate(Actors[Index]);
			}
			else if (
				Config::HumanoidUpdateNeeded && 
				!Actors[Index]->HasKeyword(Core::ActorType_Animal) && 
				!Actors[Index]->HasKeyword(Core::ActorType_Undead) && 
				!Actors[Index]->HasKeyword(Core::ActorType_Daedra)
				) {
				SetHumanoidHealRate(Actors[Index]);
			}
		}
		else {
			RemoveHealRate(Actors[Index]);
		}
	}

	Config::AllUpdateNeeded = false;
	Config::AnimalUpdateNeeded = false;
	Config::DaedraUpdateNeeded = false;
	Config::HumanoidUpdateNeeded = false;
	Config::UndeadUpdateNeeded = false;
}