#include "Config.h"

using namespace Config;

void SetConfigDefaults() {
	RaceHealthOverrides.fill(0.7f);
}

void RegisterConfigMenu() {
	if (!SKSEMenuFramework::IsInstalled()) {
		return;
	}

	SKSEMenuFramework::AddEvent(OnMenuEvent, 0.0f);

	SKSEMenuFramework::SetSection(ModName);

	SKSEMenuFramework::AddSectionItem("Settings", NPCRegenSettings::Render);
}

void __stdcall NPCRegenSettings::Render() {
	using namespace ImGuiMCP;

	BeginTable("SNHR_SettingsTable", 3);
	TableNextRow();

	TableSetColumnIndex(Left);
	TextUnformatted("Include Animals");

	TableSetColumnIndex(Center);
	IncludeAnimals ? TextUnformatted("YES") : TextUnformatted("NO");

	TableSetColumnIndex(Right);
	if (Button("Toggle Animals")) {
		IncludeAnimals = !IncludeAnimals;
		AnimalUpdateNeeded = true;
	}

	TableNextRow();

	TableSetColumnIndex(Left);
	TextUnformatted("Include Undead");

	TableSetColumnIndex(Center);
	IncludeUndead ? TextUnformatted("YES") : TextUnformatted("NO");

	TableSetColumnIndex(Right);
	if (Button("Toggle Undead")) {
		IncludeUndead = !IncludeUndead;
		UndeadUpdateNeeded = true;
	}

	TableNextRow();

	TableSetColumnIndex(Left);
	TextUnformatted("Include Daedra/Dremora");

	TableSetColumnIndex(Center);
	IncludeDaedra ? TextUnformatted("YES") : TextUnformatted("NO");

	TableSetColumnIndex(Right);
	if (Button("Toggle Daedra/Dremora")) {
		IncludeDaedra = !IncludeDaedra;
		AnimalUpdateNeeded = true;
	}

	TableNextRow();

	TableSetColumnIndex(Left);
	TextUnformatted("Override Health Regen Values");

	TableSetColumnIndex(Center);
	OverrideRegenValues ? TextUnformatted("ENABLED") : TextUnformatted("DISABLED");

	TableSetColumnIndex(Right);
	if (Button("Toggle Regen Override")) {
		OverrideRegenValues = !OverrideRegenValues;
		HumanoidUpdateNeeded = true;
	}

	ImGuiMCP::EndTable();

	if (OverrideRegenValues) {
		InputFloat("Altmer Health Regen", &RaceHealthOverrides[Altmer], 0.001f, 0.5f);

		InputFloat("Argonian Health Regen", &RaceHealthOverrides[Argonian], 0.001f, 0.5f);

		InputFloat("Bosmer Health Regen", &RaceHealthOverrides[Bosmer], 0.001f, 0.5f);

		InputFloat("Breton Health Regen", &RaceHealthOverrides[Breton], 0.001f, 0.5f);

		InputFloat("Dunmer Health Regen", &RaceHealthOverrides[Dunmer], 0.001f, 0.5f);

		InputFloat("Imperial Health Regen", &RaceHealthOverrides[Imperial], 0.001f, 0.5f);

		InputFloat("Khajiit Health Regen", &RaceHealthOverrides[Khajiit], 0.001f, 0.5f);

		InputFloat("Nord Health Regen", &RaceHealthOverrides[Nord], 0.001f, 0.5f);

		InputFloat("Orsimer Health Regen", &RaceHealthOverrides[Orsimer], 0.001f, 0.5f);

		InputFloat("Redguard Health Regen", &RaceHealthOverrides[Redguard], 0.001f, 0.5f);

		for (UINT8 Index = 0; Index < RaceHealthOverrides.size(); ++Index) {
			RaceHealthOverrides[Index] = std::clamp(RaceHealthOverrides[Index], 0.0f, 2.0f);
		}
	}

	if (IncludeAnimals) {
		InputFloat("Animal Health Regen", &AnimalHealRate, 0.001f, 0.5f);
		AnimalHealRate = std::clamp(AnimalHealRate, 0.0f, 2.0f);
	}

	if (IncludeUndead) {
		InputFloat("Undead Health Regen", &UndeadHealRate, 0.001f, 0.5f);
		UndeadHealRate = std::clamp(UndeadHealRate, 0.0f, 2.0f);
	}

	if (IncludeDaedra) {
		InputFloat("Daedra/Dremora Health Regen", &DaedraHealRate, 0.001f, 0.5f);
		DaedraHealRate = std::clamp(DaedraHealRate, 0.0f, 2.0f);
	}
	
	if (Button("Force Refresh All On Menu Exit")) {
		AllUpdateNeeded = true;
	}
	
	if (Button("Uninstall Mod")) {
		Uninstall = true;
	}
}