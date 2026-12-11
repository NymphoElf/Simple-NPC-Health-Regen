#pragma once

#include "Menu Framework/SKSEMenuFramework.h"
#include "Regen.h"

namespace Config {
	const std::string ModName = "Simple NPC Health Regen";

	enum ThreeColumnTable {
		Left,
		Center,
		Right
	};

	enum DefaultRaceIndices {
		Altmer,
		Argonian,
		Bosmer,
		Breton,
		Dunmer,
		Imperial,
		Khajiit,
		Nord,
		Orsimer,
		Redguard
	};

	inline std::array<float, 10> RaceHealthOverrides;
	inline std::array<float, 10> OriginalRaceHealthOverrides;

	inline bool MenuOpen = false;
	
	inline bool Uninstall = false;
	inline bool OverrideRegenValues = false;

	inline bool AnimalUpdateNeeded = false;
	inline bool DaedraUpdateNeeded = false;
	inline bool HumanoidUpdateNeeded = false;
	inline bool UndeadUpdateNeeded = false;

	inline bool AllUpdateNeeded = false;

	inline bool IncludeAnimals = false;
	inline float AnimalHealRate = 0.5f;
	inline float OriginalAnimalHealRate = 0.5f;

	inline bool IncludeUndead = true;
	inline float UndeadHealRate = 0.35f;
	inline float OriginalUndeadHealRate = 0.35f;

	inline bool IncludeDaedra = true;
	inline float DaedraHealRate = 0.7f;
	inline float OriginalDaedraHealRate = 0.7f;

	namespace NPCRegenSettings {
		void __stdcall Render();
	}

	inline void __stdcall OnMenuEvent(SKSEMenuFramework::Model::EventType EventType) {
		switch (EventType) {
		case SKSEMenuFramework::Model::kOpenMenu:
			MenuOpen = true;

			OriginalAnimalHealRate = AnimalHealRate;
			OriginalDaedraHealRate = DaedraHealRate;
			OriginalUndeadHealRate = UndeadHealRate;

			for (UINT8 Index = 0; Index < 10; ++Index) {
				OriginalRaceHealthOverrides[Index] = RaceHealthOverrides[Index];
			}
			break;
		case SKSEMenuFramework::Model::kCloseMenu:
			if (!MenuOpen) {
				return;
			}

			if (!OverrideRegenValues) {
				RaceHealthOverrides.fill(0.7f);
				OriginalRaceHealthOverrides.fill(0.0f);
			}

			for (UINT8 Index = 0; Index < 10; ++Index) {
				if (OriginalRaceHealthOverrides[Index] != RaceHealthOverrides[Index]) {
					HumanoidUpdateNeeded = true;
					break;
				}
			}

			if (OriginalAnimalHealRate != AnimalHealRate) {
				AnimalUpdateNeeded = true;
			}

			if (OriginalUndeadHealRate != UndeadHealRate) {
				UndeadUpdateNeeded = true;
			}

			if (OriginalDaedraHealRate != DaedraHealRate) {
				DaedraUpdateNeeded = true;
			}

			if (AllUpdateNeeded) {
				AnimalUpdateNeeded = true;
				DaedraUpdateNeeded = true;
				HumanoidUpdateNeeded = true;
				UndeadUpdateNeeded = true;
			}

			if (HumanoidUpdateNeeded || AnimalUpdateNeeded || UndeadUpdateNeeded || DaedraUpdateNeeded) {
				SetAllActorHealRates();
			}

			MenuOpen = false;
			break;
		default:
			break;
		}
	}
}

void RegisterConfigMenu();
void SetConfigDefaults();