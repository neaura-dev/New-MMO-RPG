#pragma once
#include <functional>
#include <string>

// Каждая команда хранит параметры и действие, которое будет выполнено.
class Command {
public:
    virtual ~Command() = default;
    virtual std::string execute() = 0;
};

class FunctionCommand final : public Command {
public:
    explicit FunctionCommand(std::function<std::string()> action) : action_(std::move(action)) {}
    std::string execute() override { return action_(); }
private:
    std::function<std::string()> action_;
};
