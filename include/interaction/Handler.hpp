#pragma once
#include <memory>
#include <string>

class GameFacade;
class Handler;
std::unique_ptr<Handler> create_handler_chain();

class Handler {
public:
    virtual ~Handler() = default;
    void set_next(std::unique_ptr<Handler> next) { next_ = std::move(next); }
    std::string handle(const std::string& input, GameFacade& facade);
protected:
    virtual bool execute_if_known(const std::string& input, GameFacade& facade,
                                  std::string& result) = 0;
private:
    std::unique_ptr<Handler> next_;
};
