// Handlers.cpp
#include "Handlers.h"
#include "GameFacade.h"
#include <sstream>
#include <vector>
#include <algorithm>
#include <cctype>

namespace {
    std::string toLower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    }

    std::vector<std::string> tokenize(const std::string& input) {
        std::istringstream iss(input);
        std::vector<std::string> tokens;
        std::string tok;
        while (iss >> tok) tokens.push_back(tok);
        return tokens;
    }
}

bool Handler::parseCoords(const std::string& token, int& x, int& y) {
    size_t comma = token.find(',');
    if (comma == std::string::npos) return false;
    return parseInt(token.substr(0, comma), x) && parseInt(token.substr(comma + 1), y);
}

bool Handler::parseInt(const std::string& token, int& out) {
    if (token.empty()) return false;
    try {
        size_t pos = 0;
        out = std::stoi(token, &pos);
        return pos == token.size();
    }
    catch (...) {
        return false;
    }
}

void Handler::setNext(std::unique_ptr<Handler> next) {
    next_ = std::move(next);
}

std::string Handler::handle(const std::string& input) {
    if (next_) return next_->handle(input);
    return "Неизвестная команда. Введите 'help' для списка доступных команд.";
}

class CreateHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "create") return Handler::handle(input);
        int x = 0, y = 0;
        if (t.size() != 5 || toLower(t.at(1)) != "unit" || toLower(t.at(3)) != "at" || !parseCoords(t.at(4), x, y)) {
            return "Ошибка формата. Используйте: create unit <type> at <x>,<y>";
        }
        CreateUnitCommand cmd(facade_, t.at(2), x, y);
        return cmd.execute();
    }
};

class ProduceHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "produce") return Handler::handle(input);
        int bldId = 0, x = 0, y = 0;
        if (t.size() != 7 || toLower(t.at(1)) != "unit" || toLower(t.at(3)) != "from" || !parseInt(t.at(4), bldId)
            || toLower(t.at(5)) != "at" || !parseCoords(t.at(6), x, y)) {
            return "Ошибка формата. Используйте: produce unit <type> from <bldId> at <x>,<y>";
        }
        ProduceUnitCommand cmd(facade_, bldId, t.at(2), x, y);
        return cmd.execute();
    }
};

class MoveHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "move") return Handler::handle(input);
        int id = 0, x = 0, y = 0;
        if (t.size() != 5 || toLower(t.at(1)) != "unit" || !parseInt(t.at(2), id)
            || toLower(t.at(3)) != "to" || !parseCoords(t.at(4), x, y)) {
            return "Ошибка формата. Используйте: move unit <id> to <x>,<y>";
        }
        MoveUnitCommand cmd(facade_, id, x, y);
        return cmd.execute();
    }
};

class AttackHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "attack") return Handler::handle(input);
        int atkId = 0, tgtId = 0;
        if (t.size() != 5 || toLower(t.at(1)) != "unit" || !parseInt(t.at(2), atkId)
            || toLower(t.at(3)) != "target" || !parseInt(t.at(4), tgtId)) {
            return "Ошибка формата. Используйте: attack unit <id> target <targetId>";
        }
        AttackCommand cmd(facade_, atkId, tgtId);
        return cmd.execute();
    }
};

class CollectHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "collect") return Handler::handle(input);
        int id = 0, x = 0, y = 0;
        if (t.size() != 5 || toLower(t.at(1)) != "unit" || !parseInt(t.at(2), id)
            || toLower(t.at(3)) != "at" || !parseCoords(t.at(4), x, y)) {
            return "Ошибка формата. Используйте: collect unit <id> at <x>,<y>";
        }
        CollectResourceCommand cmd(facade_, id, x, y);
        return cmd.execute();
    }
};

class DistributeHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "distribute") return Handler::handle(input);
        int amount = 0, id = 0;
        if (t.size() != 4 || !parseInt(t.at(1), amount) || toLower(t.at(2)) != "to" || !parseInt(t.at(3), id)) {
            return "Ошибка формата. Используйте: distribute <amount> to <unitId>";
        }
        DistributeResourcesCommand cmd(facade_, id, amount);
        return cmd.execute();
    }
};

class HealHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "heal") return Handler::handle(input);
        int targetId = 0, sourceId = 0;
        if (t.size() != 5 || toLower(t.at(1)) != "unit" || !parseInt(t.at(2), targetId)
            || toLower(t.at(3)) != "by" || !parseInt(t.at(4), sourceId)) {
            return "Ошибка формата. Используйте: heal unit <targetId> by <sourceId>";
        }
        HealCommand cmd(facade_, targetId, sourceId);
        return cmd.execute();
    }
};

class BuildHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "build") return Handler::handle(input);
        int x = 0, y = 0;
        if (t.size() != 4 || toLower(t.at(2)) != "at" || !parseCoords(t.at(3), x, y)) {
            return "Ошибка формата. Используйте: build <type> at <x>,<y>";
        }
        BuildBuildingCommand cmd(facade_, t.at(1), x, y);
        return cmd.execute();
    }
};

class ResearchHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty() || toLower(t.at(0)) != "research") return Handler::handle(input);
        if (t.size() != 2) {
            return "Ошибка формата. Используйте: research <tech>";
        }
        ResearchCommand cmd(facade_, t.at(1));
        return cmd.execute();
    }
};

class LoggingConfigHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty()) return Handler::handle(input);
        std::string cmd = toLower(t.at(0));

        if (cmd == "set_logger") {
            if (t.size() == 2) {
                return SetLoggerCommand(facade_, toLower(t.at(1))).execute();
            }
            if (t.size() == 3) {
                std::string arg1 = toLower(t.at(1));
                std::string arg2 = toLower(t.at(2));
                if (arg1 == "file") {
                    return SetLoggerCommand(facade_, "file", t.at(2)).execute();
                }
                if (arg1 == "console" && arg2 == "null") {
                    return SetLoggerCommand(facade_, "null").execute();
                }
            }
            return "Ошибка формата. Используйте: set_logger <console|file <filename>|null|console null>";
        }

        if (cmd == "set_format") {
            if (t.size() != 2) {
                return "Ошибка формата. Используйте: set_format <text|json|csv>";
            }
            return SetFormatCommand(facade_, toLower(t.at(1))).execute();
        }

        return Handler::handle(input);
    }
};

class SystemHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& input) override {
        auto t = tokenize(input);
        if (t.empty()) return "";
        std::string cmd = toLower(t.at(0));
        if (cmd == "stats") return StatsCommand(facade_).execute();
        if (cmd == "turn") return NextTurnCommand(facade_).execute();
        if (cmd == "help") return HelpCommand(facade_).execute();
        if (cmd == "exit") return ExitCommand(facade_).execute();
        return Handler::handle(input);
    }
};

std::unique_ptr<Handler> buildCommandChain(GameFacade& facade) {
    auto h1 = std::make_unique<CreateHandler>(facade);
    auto h2 = std::make_unique<ProduceHandler>(facade);
    auto h3 = std::make_unique<MoveHandler>(facade);
    auto h4 = std::make_unique<AttackHandler>(facade);
    auto h5 = std::make_unique<CollectHandler>(facade);
    auto h6 = std::make_unique<DistributeHandler>(facade);
    auto h7 = std::make_unique<HealHandler>(facade);
    auto h8 = std::make_unique<BuildHandler>(facade);
    auto h9 = std::make_unique<ResearchHandler>(facade);
    auto h10 = std::make_unique<LoggingConfigHandler>(facade);
    auto h11 = std::make_unique<SystemHandler>(facade);

    h10->setNext(std::move(h11));
    h9->setNext(std::move(h10));
    h8->setNext(std::move(h9));
    h7->setNext(std::move(h8));
    h6->setNext(std::move(h7));
    h5->setNext(std::move(h6));
    h4->setNext(std::move(h5));
    h3->setNext(std::move(h4));
    h2->setNext(std::move(h3));
    h1->setNext(std::move(h2));
    return h1;
}
