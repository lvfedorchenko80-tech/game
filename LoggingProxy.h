// LoggingProxy.h
#pragma once
#include "ILogger.h"
#include <memory>
#include <string>

class LoggingProxy : public ILogger {
public:
    LoggingProxy();
    void log(const LogEvent& event) override;

    void setLogger(std::unique_ptr<ILogger> logger);
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;

    void setLoggerFromString(const std::string& type, const std::string& filename = "game_log.txt");
    void setFormatterFromString(const std::string& type);

private:
    std::shared_ptr<ILogFormatter> formatter_;
    std::unique_ptr<ILogger> currentLogger_;
};
