#include "Core.h"

#include "Logger.h"
#include "Regen.h"

using namespace Core;

void InitializeCoreData() {
	Player = RE::TESForm::LookupByID<RE::Actor>(0x14);

	DataHandler = RE::TESDataHandler::GetSingleton();

	DefaultRaces[Altmer] = RE::TESForm::LookupByID<RE::TESRace>(0x00013743);
	DefaultRaces[AltmerVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x00088840);

	DefaultRaces[Argonian] = RE::TESForm::LookupByID<RE::TESRace>(0x00013740);
	DefaultRaces[ArgonianVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x0008883A);

	DefaultRaces[Bosmer] = RE::TESForm::LookupByID<RE::TESRace>(0x00013749);
	DefaultRaces[BosmerVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x00088884);

	DefaultRaces[Breton] = RE::TESForm::LookupByID<RE::TESRace>(0x00013741);
	DefaultRaces[BretonVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x0008883C);

	DefaultRaces[Dunmer] = RE::TESForm::LookupByID<RE::TESRace>(0x00013742);
	DefaultRaces[DunmerVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x0008883D);

	DefaultRaces[Imperial] = RE::TESForm::LookupByID<RE::TESRace>(0x00013744);
	DefaultRaces[ImperialVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x00088844);

	DefaultRaces[Khajiit] = RE::TESForm::LookupByID<RE::TESRace>(0x00013745);
	DefaultRaces[KhajiitVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x00088845);

	DefaultRaces[Nord] = RE::TESForm::LookupByID<RE::TESRace>(0x00013746);
	DefaultRaces[NordVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x00088794);

	DefaultRaces[Orsimer] = RE::TESForm::LookupByID<RE::TESRace>(0x00013747);
	DefaultRaces[OrsimerVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x000A82B9);

	DefaultRaces[Redguard] = RE::TESForm::LookupByID<RE::TESRace>(0x00013748);
	DefaultRaces[RedguardVampire] = RE::TESForm::LookupByID<RE::TESRace>(0x00088846);

	ActorType_Animal = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("ActorTypeAnimal");
	ActorType_Daedra = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("ActorTypeDaedra");
	ActorType_Undead = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("ActorTypeUndead");

	ActorType_Dragon = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("ActorTypeUndead");
	ActorType_Dwarven = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("ActorTypeDwarven");
}