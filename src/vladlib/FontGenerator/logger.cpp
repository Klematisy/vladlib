#include <iostream>
#include <chrono>
#include <format>

#include "logger.h"

u0 LogInfFG(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cout << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]" <<
                "[FONTGENERATOR INFO]: " << message << std::endl;
}

u0 LogWarFG(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cout << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]" <<
                "[FONTGENERATOR WARNING]: " << message << std::endl;
}

u0 LogErrFG(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cerr << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]"
                << "[FONTGENERATOR ERROR]: " << message << std::endl;
}

u0 LogFatalFG(const char* func, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::cerr << "[" << std::format("{:%H:%M:%S}", now) << "]"
                << "[" << func << "]"
                << "[FONTGENERATOR FATAL ERROR]: " << message << std::endl;
    abort();
}
