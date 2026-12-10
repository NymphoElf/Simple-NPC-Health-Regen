#pragma once

namespace Core {
	inline RE::TESDataHandler* DataHandler;
	inline RE::Actor* Player;

	inline std::array<RE::TESRace*, 20> DefaultRaces;

	enum DefaultRaceIndex {
		Altmer,
		AltmerVampire,
		Argonian,
		ArgonianVampire,
		Bosmer,
		BosmerVampire,
		Breton,
		BretonVampire,
		Dunmer,
		DunmerVampire,
		Imperial,
		ImperialVampire,
		Khajiit,
		KhajiitVampire,
		Nord,
		NordVampire,
		Orsimer,
		OrsimerVampire,
		Redguard,
		RedguardVampire,

		TotalDefaultRaces
	};
}

void InitializeCoreData();