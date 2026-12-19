// GameFacade.h
#pragma once
#include <string>
#include <memory>
#include "GameMediator.h"
#include "Handlers.h"
#include "LoggingProxy.h"

class GameFacade {
private:
    GameMediator mediator_;
    std::unique_ptr<Handler> chainHead_;
    std::shared_ptr<LoggingProxy> logger_;
    bool running_;

public:
    GameFacade(GameField& field, Base& base);

    std::shared_ptr<LoggingProxy> getLogger() const { return logger_; }
    std::string setLogger(const std::string& type, const std::string& filename = "game_log.txt");
    std::string setFormat(const std::string& formatType);

    std::string processInput(const std::string& input);
    bool isRunning() const { return running_; }
    void stop() { running_ = false; }

    std::string createUnit(const std::string& unitType, int x, int y);
    std::string produceUnit(int buildingId, const std::string& unitType, int x, int y);
    std::string moveUnit(int unitId, int newX, int newY);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, int x, int y);
    std::string distributeResources(int unitId, int amount);
    std::string heal(int targetUnitId, int healerOrBuildingId);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& techName);
    std::string getStats() const;
    std::string nextTurn();
    std::string getHelp() const;
};
