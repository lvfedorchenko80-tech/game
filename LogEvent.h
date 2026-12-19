
#pragma once
#include <string>

struct LogEvent {
    std::string timestamp;
    std::string level;   // "INFO", "WARNING", "ERROR", "ALERT"
    std::string source;  // "USER", "UNIT:<type>", "BASE", "COMBAT", "ENV"
    std::string message;

    LogEvent(std::string level, std::string source, std::string message, std::string timestamp = "");
    static std::string getCurrentTimestamp();
};

