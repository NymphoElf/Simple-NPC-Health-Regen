#pragma once

namespace InstalledMods {
	inline bool UBE;
	inline bool SkyrimRedone;
}

namespace UBE {
	inline std::array<RE::TESRace*, 16> UBERaces;

	enum UBERaceIndex {
		Altmer,
		AltmerVampire,
		Bosmer,
		BosmerVampire,
		Breton,
		BretonVampire,
		Dunmer,
		DunmerVampire,
		Imperial,
		ImperialVampire,
		Nord,
		NordVampire,
		Orsimer,
		OrsimerVampire,
		Redguard,
		RedguardVampire,

		TotalUBERaces
	};
}

void CheckInstalledMods();