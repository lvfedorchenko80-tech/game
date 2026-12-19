// Commands.h
#pragma once
#include <string>

class GameFacade;

class ICommand {
protected:
    GameFacade& facade_;
public:
    explicit ICommand(GameFacade& facade) : facade_(facade) {}
    virtual ~ICommand() = default;
    virtual std::string execute() = 0;
};

class CreateUnitCommand : public ICommand {
    std::string unitType_;
    int x_, y_;
public:
    CreateUnitCommand(GameFacade& facade, std::string type, int x, int y);
    std::string execute() override;
};

class ProduceUnitCommand : public ICommand {
    int buildingId_;
    std::string unitType_;
    int x_, y_;
public:
    ProduceUnitCommand(GameFacade& facade, int bldId, std::string type, int x, int y);
    std::string execute() override;
};

class MoveUnitCommand : public ICommand {
    int unitId_, x_, y_;
public:
    MoveUnitCommand(GameFacade& facade, int id, int x, int y);
    std::string execute() override;
};

class AttackCommand : public ICommand {
    int attackerId_, targetId_;
public:
    AttackCommand(GameFacade& facade, int attackerId, int targetId);
    std::string execute() override;
};

class CollectResourceCommand : public ICommand {
    int unitId_, x_, y_;
public:
    CollectResourceCommand(GameFacade& facade, int unitId, int x, int y);
    std::string execute() override;
};

class DistributeResourcesCommand : public ICommand {
    int unitId_, amount_;
public:
    DistributeResourcesCommand(GameFacade& facade, int unitId, int amount);
    std::string execute() override;
};

class HealCommand : public ICommand {
    int targetId_, sourceId_;
public:
    HealCommand(GameFacade& facade, int targetId, int sourceId);
    std::string execute() override;
};

class BuildBuildingCommand : public ICommand {
    std::string buildingType_;
    int x_, y_;
public:
    BuildBuildingCommand(GameFacade& facade, std::string type, int x, int y);
    std::string execute() override;
};

class ResearchCommand : public ICommand {
    std::string techName_;
public:
    ResearchCommand(GameFacade& facade, std::string tech);
    std::string execute() override;
};

class SetLoggerCommand : public ICommand {
    std::string loggerType_;
    std::string filename_;
public:
    SetLoggerCommand(GameFacade& facade, std::string type, std::string filename = "game_log.txt");
    std::string execute() override;
};

class SetFormatCommand : public ICommand {
    std::string formatType_;
public:
    SetFormatCommand(GameFacade& facade, std::string format);
    std::string execute() override;
};

class StatsCommand : public ICommand {
public:
    explicit StatsCommand(GameFacade& facade) : ICommand(facade) {}
    std::string execute() override;
};

class NextTurnCommand : public ICommand {
public:
    explicit NextTurnCommand(GameFacade& facade) : ICommand(facade) {}
    std::string execute() override;
};

class HelpCommand : public ICommand {
public:
    explicit HelpCommand(GameFacade& facade) : ICommand(facade) {}
    std::string execute() override;
};

class ExitCommand : public ICommand {
public:
    explicit ExitCommand(GameFacade& facade) : ICommand(facade) {}
    std::string execute() override;
};
