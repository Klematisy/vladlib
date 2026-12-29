#pragma once

// FONTGENERATOR LOGGER

#define LOGINF(msg)   LogInfFG(__func__, msg)
#define LOGWARN(msg)  LogWarFG(__func__, msg)
#define LOGERR(msg)   LogErrFG(__func__, msg)
#define LOGFATAL(msg) LogFatalFG(__func__, msg)

#include <string>
#include "vladlib/GraphicsAPI/graphics_api_types.h"

#define TO_STR(msg) std::to_string(msg)

u0 LogInfFG(const char* func, const std::string& message);
u0 LogWarFG(const char* func, const std::string& message);
u0 LogErrFG(const char* func, const std::string& message);
u0 LogFatalFG(const char* func, const std::string& message);