#include "SaveLoad.h"

#include "Config.h"
#include "Logger.h"

static constexpr std::uint32_t kPluginID = 'SNHR'; // Set any unique id for your plugin here
static constexpr std::uint32_t kConfigRecord = 'CONF';
static constexpr std::uint32_t kVersion = 1;

inline void SaveCallback(SKSE::SerializationInterface* Serializer) {
	if (Serializer->OpenRecord(kConfigRecord, kVersion)) {
		for (UINT8 Index = 0; Index < 10; ++Index) {
			Serializer->WriteRecordData(&Config::RaceHealthOverrides[Index], sizeof(float));
			Serializer->WriteRecordData(&Config::OriginalRaceHealthOverrides[Index], sizeof(float));
		}

		Serializer->WriteRecordData(&Config::AnimalHealRate, sizeof(float));
		Serializer->WriteRecordData(&Config::UndeadHealRate, sizeof(float));
		Serializer->WriteRecordData(&Config::DaedraHealRate, sizeof(float));

		Serializer->WriteRecordData(&Config::IncludeAnimals, sizeof(bool));
		Serializer->WriteRecordData(&Config::IncludeUndead, sizeof(bool));
		Serializer->WriteRecordData(&Config::IncludeDaedra, sizeof(bool));
	}
}

inline void LoadCallback(SKSE::SerializationInterface* Serializer) {
	UINT32 Type, Version, Length;
	while (Serializer->GetNextRecordInfo(Type, Version, Length)) {
		switch (Type) {
		case kConfigRecord:
			for (UINT8 Index = 0; Index < 10; ++Index) {
				Serializer->ReadRecordData(&Config::RaceHealthOverrides[Index], sizeof(float));
				Serializer->ReadRecordData(&Config::OriginalRaceHealthOverrides[Index], sizeof(float));
			}

			Serializer->ReadRecordData(&Config::AnimalHealRate, sizeof(float));
			Serializer->ReadRecordData(&Config::UndeadHealRate, sizeof(float));
			Serializer->ReadRecordData(&Config::DaedraHealRate, sizeof(float));

			Serializer->ReadRecordData(&Config::IncludeAnimals, sizeof(bool));
			Serializer->ReadRecordData(&Config::IncludeUndead, sizeof(bool));
			Serializer->ReadRecordData(&Config::IncludeDaedra, sizeof(bool));
			break;
		default:
			Logger::Log("<C++ Save Load> [LoadCallback] CRITICAL ERROR: Unknown Record! Type: " + std::to_string(Type) + " | Version: " + std::to_string(Version) + " | Length: " + std::to_string(Length), Logger::Core, Logger::Critical);
			break;
		}
	}
}

inline void RevertCallback(SKSE::SerializationInterface*) {
	Config::RaceHealthOverrides.fill(0.7f);
	Config::OriginalRaceHealthOverrides.fill(0.0f);
}

void RegisterCoSaveSerializer()
{
	auto* serializer = SKSE::GetSerializationInterface();
	serializer->SetUniqueID(kPluginID);
	serializer->SetSaveCallback(SaveCallback);
	serializer->SetLoadCallback(LoadCallback);
	serializer->SetRevertCallback(RevertCallback);

	logs::critical("CoSave Serializer Registered!");
}