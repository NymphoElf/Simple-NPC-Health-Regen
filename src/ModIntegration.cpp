#include "ModIntegration.h"

#include "Core.h"
#include "Logger.h"

void LogFoundOrMissing(std::string ModName, bool Found) {
    if (Found) {
        Logger::Log("<ModIntegration> [CheckInstalledMods] " + ModName + ": FOUND", Logger::Core, Logger::Critical);
    }
    else {
        Logger::Log("<ModIntegration> [CheckInstalledMods] " + ModName + ": MISSING", Logger::Core, Logger::Critical);
    }
}

void CheckInstalledMods() {
    const RE::TESFile* UBE = Core::DataHandler->LookupLoadedModByName("UBE_AllRace.esp");
    InstalledMods::UBE = UBE;

    if (InstalledMods::UBE) {
        UBE::UBERaces[UBE::Altmer] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A1A2));
        UBE::UBERaces[UBE::AltmerVampire] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A1A3));
        UBE::UBERaces[UBE::Bosmer] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A1AC));
        UBE::UBERaces[UBE::BosmerVampire] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A1AD));
        UBE::UBERaces[UBE::Breton] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5734));
        UBE::UBERaces[UBE::BretonVampire] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5735));
        UBE::UBERaces[UBE::Dunmer] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A198));
        UBE::UBERaces[UBE::DunmerVampire] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A199));
        UBE::UBERaces[UBE::Imperial] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A179));
        UBE::UBERaces[UBE::ImperialVampire] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A17A));
        UBE::UBERaces[UBE::Nord] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A184));
        UBE::UBERaces[UBE::NordVampire] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A185));
        UBE::UBERaces[UBE::Orsimer] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A1B0));
        UBE::UBERaces[UBE::OrsimerVampire] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A1B1));
        UBE::UBERaces[UBE::Redguard] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A18E));
        UBE::UBERaces[UBE::RedguardVampire] = RE::TESForm::LookupByID<RE::TESRace>(UBE->GetFormID(0x5A18F));
    }
    else {
        UBE::UBERaces.fill(nullptr);
    }
    LogFoundOrMissing("UBE", InstalledMods::UBE);

    const RE::TESFile* SkyrimRedone = Core::DataHandler->LookupLoadedLightModByName("Skyrim AE Redone - Races.esp");
    InstalledMods::SkyrimRedone = SkyrimRedone;

    LogFoundOrMissing("T3nd0's Skyrim AE Redone (Race Module)", InstalledMods::SkyrimRedone);
}