#pragma once

namespace Core {
	inline RE::TESDataHandler* DataHandler;
	inline RE::Actor* Player;

	//Optional Include
	inline RE::BGSKeyword* ActorType_Animal;
	inline RE::BGSKeyword* ActorType_Undead;
	inline RE::BGSKeyword* ActorType_Daedra;

	//Forced Exclude
	inline RE::BGSKeyword* ActorType_Dragon;
	inline RE::BGSKeyword* ActorType_Dwarven;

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