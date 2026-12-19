
#include "LogEvent.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

LogEvent::LogEvent(std::string lvl, std::string src, std::string msg, std::string ts)
    : timestamp(ts.empty() ? getCurrentTimestamp() : std::move(ts)),
    level(std::move(lvl)),
    source(std::move(src)),
    message(std::move(msg)) {
}

std::string LogEvent::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf{};
#ifdef _WIN32
    localtime_s(&tm_buf, &now_c);
#else
    localtime_r(&now_c, &tm_buf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}
