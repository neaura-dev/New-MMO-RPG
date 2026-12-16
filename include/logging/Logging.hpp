#pragma once

#include <fstream>
#include <memory>
#include <string>

struct LogEvent {
    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;

    LogEvent(const std::string& level, const std::string& source, const std::string& message);
};

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
};

class TextFormatter final : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class JsonFormatter final : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class CsvFormatter final : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void setFormatter(std::shared_ptr<const ILogFormatter> formatter);
protected:
    std::shared_ptr<const ILogFormatter> formatter_ = std::make_shared<TextFormatter>();
};

class ConsoleLogger final : public ILogger {
public:
    void log(const LogEvent& event) override;
};

class FileLogger final : public ILogger {
public:
    explicit FileLogger(const std::string& filename);
    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;
    void log(const LogEvent& event) override;
private:
    std::ofstream file_;
};

class NullLogger final : public ILogger {
public:
    void log(const LogEvent&) override {}
};

class LoggingProxy final : public ILogger {
public:
    LoggingProxy();
    void log(const LogEvent& event) noexcept override;
    void setLogger(std::unique_ptr<ILogger> logger);
    void setFormatter(std::shared_ptr<const ILogFormatter> formatter) override;
    void setLoggerFromString(const std::string& type, const std::string& filename);
    void setFormatterFromString(const std::string& type);
private:
    std::unique_ptr<ILogger> currentLogger_;
};

