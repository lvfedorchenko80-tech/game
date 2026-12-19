
#pragma once
#include "ILogFormatter.h"

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class JsonFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
private:
    static std::string escapeJson(const std::string& input);
};

class CsvFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
private:
    static std::string sanitizeCsv(const std::string& input);
};

