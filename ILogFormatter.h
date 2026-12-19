// ILogFormatter.h
#pragma once
#include "LogEvent.h"
#include <memory>
#include <string>

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
};

std::unique_ptr<ILogFormatter> createFormatter(const std::string& type);
