#pragma once

namespace Logger {
	enum LoggingType : unsigned int {
		Misc,
		Core,
		NPC,
		Config,

		Debug,

		TotalTypes
	};

	enum LoggingLevel : unsigned int {
		Info,
		Warning,
		Error,
		Critical //ALWAYS ENABLED
	};

	inline bool LoggingTypeEnabled[TotalTypes] = {
		true, //Misc
		true, //Core
		true, //NPC
		true, //Config
		true  //Debug
	};

	inline bool LoggingLevelEnabled[3] = {
		true, //Info
		true, //Warning
		true  //Error
	};

	void Log(std::string logString, Logger::LoggingType loggingType, Logger::LoggingLevel severity);
}

std::string LogActorData(RE::Actor* ThisActor);
std::string LogFormData(RE::TESForm* ThisForm);