#include <iostream>
#include <chrono>
#include <format>

#include "logger.h"
#include "GL/glew.h"

u0 LogInfGL(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cout << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]" <<
                "[OPENGL INFO]: " << message << std::endl;
}

u0 LogWarGL(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cout << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]" <<
                "[OPENGL WARNING]: " << message << std::endl;
}

u0 LogErrGL(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cerr << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]"
                << "[OPENGL ERROR]: " << message << std::endl;
}

u0 LogFatalGL(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cerr << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]"
                << "[OPENGL FATAL ERROR]: " << message << std::endl;
    abort();
}

bool glLogError(std::string func, u32 line) {
    while (GLenum error = glGetError()) {
        LOGERR("GLERR: " + func + ":" + TO_STR(line) + ": " + TO_STR(i32(error)));
        return false;
    }
    return true;
}

u0 glClearError() {
    while (glGetError() != GL_NO_ERROR);
}
