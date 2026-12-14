#pragma once
#include <string>
#include <memory>
#include "Commands.h"

class GameFacade;

class Handler {
protected:
    GameFacade& facade_;
    std::unique_ptr<Handler> next_;

    static bool parseCoords(const std::string& token, int& x, int& y);
    static bool parseInt(const std::string& token, int& out);

public:
    explicit Handler(GameFacade& facade) : facade_(facade) {}
    virtual ~Handler() = default;

    void setNext(std::unique_ptr<Handler> next);
    virtual std::string handle(const std::string& input);
};

std::unique_ptr<Handler> buildCommandChain(GameFacade& facade);

