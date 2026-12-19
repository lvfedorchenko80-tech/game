// Commands.cpp
#include "Commands.h"
#include "GameFacade.h"
#include <utility>

CreateUnitCommand::CreateUnitCommand(GameFacade& facade, std::string type, int x, int y)
    : ICommand(facade), unitType_(std::move(type)), x_(x), y_(y) {
}
std::string CreateUnitCommand::execute() { return facade_.createUnit(unitType_, x_, y_); }

ProduceUnitCommand::ProduceUnitCommand(GameFacade& facade, int bldId, std::string type, int x, int y)
    : ICommand(facade), buildingId_(bldId), unitType_(std::move(type)), x_(x), y_(y) {
}
std::string ProduceUnitCommand::execute() { return facade_.produceUnit(buildingId_, unitType_, x_, y_); }

MoveUnitCommand::MoveUnitCommand(GameFacade& facade, int id, int x, int y)
    : ICommand(facade), unitId_(id), x_(x), y_(y) {
}
std::string MoveUnitCommand::execute() { return facade_.moveUnit(unitId_, x_, y_); }

AttackCommand::AttackCommand(GameFacade& facade, int attackerId, int targetId)
    : ICommand(facade), attackerId_(attackerId), targetId_(targetId) {
}
std::string AttackCommand::execute() { return facade_.attack(attackerId_, targetId_); }

CollectResourceCommand::CollectResourceCommand(GameFacade& facade, int unitId, int x, int y)
    : ICommand(facade), unitId_(unitId), x_(x), y_(y) {
}
std::string CollectResourceCommand::execute() { return facade_.collectResource(unitId_, x_, y_); }

DistributeResourcesCommand::DistributeResourcesCommand(GameFacade& facade, int unitId, int amount)
    : ICommand(facade), unitId_(unitId), amount_(amount) {
}
std::string DistributeResourcesCommand::execute() { return facade_.distributeResources(unitId_, amount_); }

HealCommand::HealCommand(GameFacade& facade, int targetId, int sourceId)
    : ICommand(facade), targetId_(targetId), sourceId_(sourceId) {
}
std::string HealCommand::execute() { return facade_.heal(targetId_, sourceId_); }

BuildBuildingCommand::BuildBuildingCommand(GameFacade& facade, std::string type, int x, int y)
    : ICommand(facade), buildingType_(std::move(type)), x_(x), y_(y) {
}
std::string BuildBuildingCommand::execute() { return facade_.buildBuilding(buildingType_, x_, y_); }

ResearchCommand::ResearchCommand(GameFacade& facade, std::string tech)
    : ICommand(facade), techName_(std::move(tech)) {
}
std::string ResearchCommand::execute() { return facade_.research(techName_); }

SetLoggerCommand::SetLoggerCommand(GameFacade& facade, std::string type, std::string filename)
    : ICommand(facade), loggerType_(std::move(type)), filename_(std::move(filename)) {
}
std::string SetLoggerCommand::execute() { return facade_.setLogger(loggerType_, filename_); }

SetFormatCommand::SetFormatCommand(GameFacade& facade, std::string format)
    : ICommand(facade), formatType_(std::move(format)) {
}
std::string SetFormatCommand::execute() { return facade_.setFormat(formatType_); }

std::string StatsCommand::execute() { return facade_.getStats(); }
std::string NextTurnCommand::execute() { return facade_.nextTurn(); }
std::string HelpCommand::execute() { return facade_.getHelp(); }

std::string ExitCommand::execute() {
    facade_.stop();
    return "Завершение игровой сессии...";
}
