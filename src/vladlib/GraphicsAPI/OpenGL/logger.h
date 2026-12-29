#pragma once

// OPENGL LOGGER

#define LOGINF(msg)   LogInfGL(__func__, msg)
#define LOGWARN(msg)  LogWarGL(__func__, msg)
#define LOGERR(msg)   LogErrGL(__func__, msg)
#define LOGFATAL(msg) LogFatalGL(__func__, msg)

#include <string>
#include "../graphics_api_types.h"

#define TO_STR(msg) std::to_string(msg)

u0 LogInfGL(const char* func, const std::string& message);
u0 LogWarGL(const char* func, const std::string& message);
u0 LogErrGL(const char* func, const std::string& message);
u0 LogFatalGL(const char* func, const std::string& message);

bool glLogError(std::string func, u32 line);
u0 glClearError();

#define GL_LOG_ERROR() glLogError(__func__, __LINE__)

// inline u0 GLLogAllErrors() {
//     while (1) {
//         GLenum error = glGetError();
//         if (error == GL_NO_ERROR) break;
//         LOGERR("OpenGL Error "s + TO_STR(i32(error)));
//     }
// }

#ifdef __GLDEBUG__
#define GlCall(x) glClearError(); \
                  x;              \
                  glLogError(__func__, __LINE__);
#else
#define GlCall(x) x
#endif
