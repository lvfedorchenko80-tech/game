// Formatters.cpp
#include "Formatters.h"
#include <sstream>
#include <stdexcept>

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "[" << event.timestamp << "] [" << event.level << "] [" << event.source << "] " << event.message;
    return oss.str();
}

std::string JsonFormatter::escapeJson(const std::string& input) {
    std::ostringstream oss;
    for (char c : input) {
        switch (c) {
        case '"':  oss << "\\\""; break;
        case '\\': oss << "\\\\"; break;
        case '\b': oss << "\\b";  break;
        case '\f': oss << "\\f";  break;
        case '\n': oss << "\\n";  break;
        case '\r': oss << "\\r";  break;
        case '\t': oss << "\\t";  break;
        default:   oss << c;      break;
        }
    }
    return oss.str();
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "{"
        << "\"timestamp\":\"" << escapeJson(event.timestamp) << "\","
        << "\"level\":\"" << escapeJson(event.level) << "\","
        << "\"source\":\"" << escapeJson(event.source) << "\","
        << "\"message\":\"" << escapeJson(event.message) << "\""
        << "}";
    return oss.str();
}

std::string CsvFormatter::sanitizeCsv(const std::string& input) {
    std::string result = input;
    for (char& c : result) {
        if (c == ';' || c == '\n' || c == '\r') {
            c = ' ';
        }
    }
    return result;
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << sanitizeCsv(event.timestamp) << ";"
        << sanitizeCsv(event.level) << ";"
        << sanitizeCsv(event.source) << ";"
        << sanitizeCsv(event.message);
    return oss.str();
}

std::unique_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_unique<TextFormatter>();
    if (type == "json") return std::make_unique<JsonFormatter>();
    if (type == "csv")  return std::make_unique<CsvFormatter>();
    throw std::invalid_argument("Unknown formatter type: " + type);
}
