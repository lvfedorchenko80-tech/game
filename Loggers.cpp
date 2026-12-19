// Loggers.cpp
#include "Loggers.h"
#include <iostream>
#include <stdexcept>

ConsoleLogger::ConsoleLogger(std::shared_ptr<ILogFormatter> formatter)
    : formatter_(std::move(formatter)) {
}

void ConsoleLogger::log(const LogEvent& event) {
    if (formatter_) {
        std::cout << formatter_->format(event) << std::endl;
    }
}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}

FileLogger::FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter)
    : file_(filename, std::ios::app), formatter_(std::move(formatter)) {
    if (!file_.is_open()) {
        throw std::runtime_error("Failed to open log file: " + filename);
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    if (!file_.is_open()) {
        throw std::runtime_error("Log file is not open");
    }
    if (formatter_) {
        file_ << formatter_->format(event) << "\n";
        file_.flush();
        if (file_.fail()) {
            throw std::runtime_error("Failed to write to log file");
        }
    }
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}
