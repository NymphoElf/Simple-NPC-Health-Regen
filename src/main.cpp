#include <spdlog/sinks/msvc_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/spdlog.h>
#include <vector>

#include "Core.h"
#include "Config.h"
#include "ModIntegration.h"
#include "SaveLoad.h"
#include "Regen.h"

void InitializeLog()
{
	auto path = SKSE::log::log_directory();
	if (!path)
	{
		logs::error("failed to get known folder path");
		return;
	}

	*path /= std::format("{}.log", SKSE::GetPluginName());

	std::vector<spdlog::sink_ptr> sinks{
		std::make_shared<spdlog::sinks::rotating_file_sink_mt>(path->string(), 0x6400000, 4, true),
		std::make_shared<spdlog::sinks::msvc_sink_mt>()
	};

	auto logger = std::make_shared<spdlog::logger>("global", sinks.begin(), sinks.end());
	logger->set_level(spdlog::level::trace);
	logger->flush_on(spdlog::level::trace);

	spdlog::set_default_logger(std::move(logger));
	spdlog::set_pattern("[%T.%e] [%=5t] [%L] %v");

	logs::info("{} v{}", SKSE::GetPluginName(), SKSE::GetPluginVersion());
}

void OnMessage(SKSE::MessagingInterface::Message* message) {
	logs::info("Message Type: {}", message->type);
	std::string essPath = "";
	switch (message->type) {
	case SKSE::MessagingInterface::kPostLoad: //after main game loads
		logs::info("Post Load");
		break;
	case SKSE::MessagingInterface::kPostPostLoad: //after main game loads and DLLs have time to do something
		logs::info("Post Post Load");
		break;
	case SKSE::MessagingInterface::kInputLoaded:
		logs::info("Input Loaded");
		break;
	case SKSE::MessagingInterface::kDataLoaded: //After PLUGIN (esp/esm/esl) files are loaded
		logs::info("Data Loaded");

		InitializeCoreData();

		SetConfigDefaults();

		CheckInstalledMods();
		break;
	case SKSE::MessagingInterface::kNewGame:
		logs::info("New Game");

		Config::DaedraUpdateNeeded = true;
		Config::HumanoidUpdateNeeded = true;
		Config::UndeadUpdateNeeded = true;

		SetAllActorHealRates();
		break;
	case SKSE::MessagingInterface::kSaveGame:
		logs::info("Save Game");
		essPath = std::string{ (char*)message->data, message->dataLen };
		logs::info("Saving Game: {}", essPath);
		break;
	case SKSE::MessagingInterface::kDeleteGame:
		logs::info("Deleted Game");
		essPath = std::string{ (char*)message->data, message->dataLen };
		logs::info("Deleted Save: {}", essPath);
		break;
	case SKSE::MessagingInterface::kPreLoadGame:
		logs::info("Pre Load Game");
		essPath = std::string{ (char*)message->data, message->dataLen };
		logs::info("Loading Save: {}", essPath);
		break;
	case SKSE::MessagingInterface::kPostLoadGame:
		logs::info("Post Load Game");
		break;
	default:
		logs::info("Unknown Message of type: {}", message->type);
		break;
	}
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
	SKSE::InitInfo InitInfo = { false };
	SKSE::Init(a_skse, InitInfo);
	InitializeLog();

	logs::info("Mammaries And Lactation DLL Initialized!");

	SKSE::GetMessagingInterface()->RegisterListener(OnMessage);

	RegisterCoSaveSerializer();

	RegisterConfigMenu();

	return true;
}