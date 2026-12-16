#include "../Public/Logger.hpp"

Logger& Logger::instance()
{
    static Logger instance;
    return instance;
}

void Logger::set_log_file(const std::string& filename)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_file.is_open())
        m_file.close();

    m_file.open(filename, std::ios::out | std::ios::app);
}

void Logger::log(LogLevel lvl, std::string_view msg)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    std::string out = format(lvl, msg);

    std::cout << out << '\n';

    if (m_file.is_open())
        m_file << out << '\n';
}


const char* Logger::level_to_string(LogLevel level) const
{
    switch (level)
    {
        case LogLevel::Trace:    return "TRACE";
        case LogLevel::Info:     return "INFO";
        case LogLevel::Warning:  return "WARNING";
        case LogLevel::Error:    return "ERROR";
        case LogLevel::Critical: return "CRITICAL";
        default:                 return "UNKNOWN";
    }
}

std::string Logger::format(LogLevel lvl, std::string_view msg) const
{
    return "[" + get_timestamp() + "] [" +
        level_to_string(lvl) + "] " + std::string(msg);
}


std::string Logger::get_timestamp() const
{
    std::time_t now = std::time(nullptr);

    std::tm time_info{};

#ifdef _WIN32
    localtime_s(&time_info, &now);
#else
    localtime_r(&now, &time_info);
#endif

    char buffer[32];

    std::strftime(
        buffer,
        sizeof(buffer),
        "%H:%M:%S",
        &time_info
    );

    return buffer;
}