#pragma once

// DRAWUTILS LOGGER

#define LOGINF(msg)   LogInfDU(__func__, msg)
#define LOGWARN(msg)  LogWarDU(__func__, msg)
#define LOGERR(msg)   LogErrDU(__func__, msg)
#define LOGFATAL(msg) LogFatalDU(__func__, msg)

#include <string>
#include "vladlib/GraphicsAPI/graphics_api_types.h"

#define TO_STR(msg) std::to_string(msg)

u0 LogInfDU(const char* func, const std::string& message);
u0 LogWarDU(const char* func, const std::string& message);
u0 LogErrDU(const char* func, const std::string& message);
u0 LogFatalDU(const char* func, const std::string& message);
