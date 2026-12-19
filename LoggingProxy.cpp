// LoggingProxy.cpp
#include "LoggingProxy.h"
#include "Formatters.h"
#include "Loggers.h"
#include <stdexcept>

LoggingProxy::LoggingProxy()
    : formatter_(std::make_shared<TextFormatter>()),
    currentLogger_(std::make_unique<ConsoleLogger>(formatter_)) {
}

void LoggingProxy::log(const LogEvent& event) {
    if (currentLogger_) {
        currentLogger_->log(event);
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (logger) {
        logger->setFormatter(formatter_);
        currentLogger_ = std::move(logger);
    }
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
        if (currentLogger_) {
            currentLogger_->setFormatter(formatter_);
        }
    }
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "console") {
        setLogger(std::make_unique<ConsoleLogger>(formatter_));
    }
    else if (type == "file") {
        setLogger(std::make_unique<FileLogger>(filename, formatter_));
    }
    else if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
    }
    else {
        throw std::invalid_argument("Unknown logger type: " + type);
    }
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
    setFormatter(std::shared_ptr<ILogFormatter>(createFormatter(type)));
}
