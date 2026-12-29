#include <iostream>
#include <chrono>
#include <format>
#include <cassert>

#include "logger.h"

u0 LogInfDU(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cout << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]" <<
                "[DRAWUTILS INFO]: " << message << std::endl;
}

u0 LogWarDU(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cout << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]" <<
                "[DRAWUTILS WARNING]: " << message << std::endl;
}

u0 LogErrDU(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cerr << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]"
                << "[DRAWUTILS ERROR]: " << message << std::endl;
}

u0 LogFatalDU(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cerr << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]"
                << "[DRAWUTILS FATAL ERROR]: " << message << std::endl;
    assert(1);
}
