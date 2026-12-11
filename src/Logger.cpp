#include "Logger.h"

void WriteLog(std::string logString, Logger::LoggingLevel severity) {
	switch (severity) {
	case 0:
		logs::info("{}", logString);
		break;
	case 1:
		logs::warn("{}", logString);
		break;
	case 2:
		logs::error("{}", logString);
		break;
	case 3:
		logs::critical("{}", logString);
		break;
	default:
		logs::info("{}", logString);
		break;
	};
}

namespace Logger {
	void Log(std::string logString, Logger::LoggingType loggingType, Logger::LoggingLevel severity) {
		if (severity == Logger::Critical) {
			WriteLog(logString, severity);
		}
		/*else if (loggingType == Logger::Debug && Logger::LoggingTypeEnabled[Logger::Debug]) {
			WriteLog(logString, severity);
		}*/
		else if (Logger::LoggingTypeEnabled[loggingType] && Logger::LoggingLevelEnabled[severity]) {
			WriteLog(logString, severity);
		}
	}
}

std::string LogActorData(RE::Actor* ThisActor) {
	if (ThisActor) {
		return std::string(ThisActor->GetActorBase()->GetName()) + " (" + std::format("{:08X}", ThisActor->GetFormID()) + ")";
	}
	else {
		return "NULL (00000000)";
	}
}

std::string LogFormData(RE::TESForm* ThisForm) {
	if (ThisForm) {
		return std::string(ThisForm->GetName()) + " (" + std::format("{:08X}", ThisForm->GetFormID()) + ")";
	}
	else {
		return "NULL (00000000)";
	}
}