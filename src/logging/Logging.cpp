#include <logging/Logging.hpp>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
std::string timestamp() {
    const auto now = std::time(nullptr);
    std::tm utc{};
#ifdef _WIN32
    gmtime_s(&utc, &now);
#else
    gmtime_r(&now, &utc);
#endif
    std::ostringstream out;
    out << std::put_time(&utc, "%Y-%m-%dT%H:%M:%SZ");
    return out.str();
}

std::string jsonString(const std::string& value) {
    std::ostringstream out;
    out << '"';
    for (unsigned char ch : value) {
        if (ch == '"' || ch == '\\') {
            out << '\\' << static_cast<char>(ch);
        } else if (ch < 32 || ch >= 127) {
            out << "\\u00" << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(ch);
        } else {
            out << static_cast<char>(ch);
        }
    }
    out << '"';
    return out.str();
}

std::string csvField(std::string value) {
    for (char& ch : value) {
        if (ch == ';' || ch == '\r' || ch == '\n') ch = ' ';
    }
    if (value.find('"') == std::string::npos) return value;
    std::string quoted = "\"";
    for (char ch : value) {
        if (ch == '"') quoted += '"';
        quoted += ch;
    }
    return quoted + '"';
}

std::shared_ptr<const ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_shared<TextFormatter>();
    if (type == "json") return std::make_shared<JsonFormatter>();
    if (type == "csv") return std::make_shared<CsvFormatter>();
    throw std::invalid_argument("Unknown log format. Use text, json, or csv.");
}
}

LogEvent::LogEvent(const std::string& level, const std::string& source, const std::string& message)
    : timestamp(::timestamp()), level(level), source(source), message(message) {}

std::string TextFormatter::format(const LogEvent& e) const {
    return "[" + e.timestamp + "] [" + e.level + "] [" + e.source + "] " + e.message;
}

std::string JsonFormatter::format(const LogEvent& e) const {
    return "{\"timestamp\":" + jsonString(e.timestamp) + ",\"level\":" + jsonString(e.level)
        + ",\"source\":" + jsonString(e.source) + ",\"message\":" + jsonString(e.message) + "}";
}

std::string CsvFormatter::format(const LogEvent& e) const {
    return csvField(e.timestamp) + ';' + csvField(e.level) + ';' + csvField(e.source) + ';' + csvField(e.message);
}

void ILogger::setFormatter(std::shared_ptr<const ILogFormatter> formatter) {
    if (!formatter) throw std::invalid_argument("A log formatter is required.");
    formatter_ = std::move(formatter);
}

void ConsoleLogger::log(const LogEvent& event) {
    std::cout << formatter_->format(event) << '\n';
}

FileLogger::FileLogger(const std::string& filename) : file_(filename, std::ios::app | std::ios::binary) {
    if (!file_) throw std::runtime_error("Cannot open the log file.");
}

void FileLogger::log(const LogEvent& event) {
    file_ << formatter_->format(event) << '\n' << std::flush;
    if (!file_) throw std::runtime_error("Cannot write to the log file.");
}

LoggingProxy::LoggingProxy() : currentLogger_(std::make_unique<NullLogger>()) {}

void LoggingProxy::log(const LogEvent& event) noexcept {
    try {
        currentLogger_->log(event);
    } catch (const std::exception& error) {
        std::cerr << "[LOG ERROR] " << error.what() << '\n';
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (!logger) throw std::invalid_argument("A logger is required.");
    logger->setFormatter(formatter_);
    currentLogger_ = std::move(logger);
}

void LoggingProxy::setFormatter(std::shared_ptr<const ILogFormatter> formatter) {
    currentLogger_->setFormatter(formatter);
    ILogger::setFormatter(std::move(formatter));
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "console") setLogger(std::make_unique<ConsoleLogger>());
    else if (type == "null") setLogger(std::make_unique<NullLogger>());
    else if (type == "file") setLogger(std::make_unique<FileLogger>(filename));
    else throw std::invalid_argument("Unknown logger. Use console, file, or null.");
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
    setFormatter(createFormatter(type));
}

