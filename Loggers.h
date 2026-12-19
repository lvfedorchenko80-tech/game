// Loggers.h
#pragma once
#include "ILogger.h"
#include <fstream>
#include <string>

class NullLogger : public ILogger {
public:
    void log(const LogEvent& event) override {}
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override {}
};

class ConsoleLogger : public ILogger {
public:
    explicit ConsoleLogger(std::shared_ptr<ILogFormatter> formatter);
    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
private:
    std::shared_ptr<ILogFormatter> formatter_;
};

class FileLogger : public ILogger {
public:
    FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
private:
    std::ofstream file_;
    std::shared_ptr<ILogFormatter> formatter_;
};

