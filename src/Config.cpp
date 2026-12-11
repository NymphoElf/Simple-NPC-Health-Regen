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
	TextUnformatted("Override Health Regen Values");

	TableSetColumnIndex(Center);
	OverrideRegenValues ? TextUnformatted("Enabled") : TextUnformatted("Disabled");

	TableSetColumnIndex(Right);
	if (Button("Toggle Regen Override")) {
		OverrideRegenValues = !OverrideRegenValues;
		RegenUpdateNeeded = true;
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
	
	if (Button("Force Refresh On Menu Exit")) {
		RegenUpdateNeeded = true;
	}
	
	if (Button("Uninstall Mod")) {
		Uninstall = true;
	}
}