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

	inline bool RegenUpdateNeeded = false;

	namespace NPCRegenSettings {
		void __stdcall Render();
	}

	inline void __stdcall OnMenuEvent(SKSEMenuFramework::Model::EventType EventType) {
		switch (EventType) {
		case SKSEMenuFramework::Model::kOpenMenu:
			MenuOpen = true;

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
					RegenUpdateNeeded = true;
					break;
				}
			}

			if (RegenUpdateNeeded) {
				SetAllActorHealRates();
				RegenUpdateNeeded = false;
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