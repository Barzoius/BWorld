#pragma once

#include "Logger.hpp"

#define LOG_TRACE(...) \
    Logger::instance().log(LogLevel::Trace, __VA_ARGS__)

#define LOG_INFO(...) \
    Logger::instance().log(LogLevel::Info, __VA_ARGS__)

#define LOG_WARNING(...) \
    Logger::instance().log(LogLevel::Warning, __VA_ARGS__)

#define LOG_ERROR(...) \
    Logger::instance().log(LogLevel::Error, __VA_ARGS__)

#define LOG_CRITICAL(...) \
    Logger::instance().log(LogLevel::Critical, __VA_ARGS__)