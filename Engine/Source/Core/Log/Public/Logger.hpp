#pragma once

#include "LogLevel.hpp"
#include "LogMacros.hpp"

#include <iostream>
#include <fstream>
#include <mutex>
#include <string>
#include <ctime>
#include <cassert>
#include <cstdarg>
#include <vector>
#include <format>
#include <string_view>

class Logger
{
public:
    static Logger& instance();

    void set_log_file(const std::string&);

    void log(LogLevel, std::string_view);

    template<typename... Args>
    void log(LogLevel lvl, std::format_string<Args...> fmt, Args&&... args)
    {
        log(lvl, std::format(fmt, std::forward<Args>(args)...));
    }

private:
    Logger() = default;

    std::string get_timestamp() const;
    const char* level_to_string(LogLevel) const;
    std::string format(LogLevel lvl, std::string_view msg) const;

    std::mutex    m_mutex;
    std::ofstream m_file;
};