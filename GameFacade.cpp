// GameFacade.cpp
#include "GameFacade.h"
#include <exception>

GameFacade::GameFacade(GameField& field, Base& base)
    : mediator_(field, base),
    logger_(std::make_shared<LoggingProxy>()),
    running_(true) {
    chainHead_ = buildCommandChain(*this);
    base.setLogger(logger_);
    field.getMap().setLogger(logger_);
    for (Unit* u : field) {
        if (u) u->setLogger(logger_);
    }
}

std::string GameFacade::setLogger(const std::string& type, const std::string& filename) {
    try {
        logger_->setLoggerFromString(type, filename);
        if (type == "file") {
            return "Логгер переключён на файл: " + filename;
        }
        return "Логгер переключён на: " + type;
    }
    catch (const std::exception& ex) {
        return std::string("Ошибка настройки логгера: ") + ex.what();
    }
}

std::string GameFacade::setFormat(const std::string& formatType) {
    try {
        logger_->setFormatterFromString(formatType);
        return "Формат логирования изменён на: " + formatType;
    }
    catch (const std::exception& ex) {
        return std::string("Ошибка настройки формата: ") + ex.what();
    }
}

std::string GameFacade::processInput(const std::string& input) {
    if (!chainHead_) return "Ошибка: цепочка обработчиков не инициализирована.";
    if (logger_ && !input.empty()) {
        logger_->log(LogEvent("INFO", "USER", input));
    }
    std::string result = chainHead_->handle(input);
    if (logger_ && result.rfind("Ошибка", 0) == 0) {
        logger_->log(LogEvent("ERROR", "USER", result));
    }
    return result;
}

std::string GameFacade::createUnit(const std::string& unitType, int x, int y) {
    return mediator_.createUnit(unitType, x, y);
}

std::string GameFacade::produceUnit(int buildingId, const std::string& unitType, int x, int y) {
    return mediator_.produceUnit(buildingId, unitType, x, y);
}

std::string GameFacade::moveUnit(int unitId, int newX, int newY) {
    return mediator_.moveUnit(unitId, newX, newY);
}

std::string GameFacade::attack(int attackerId, int targetId) {
    return mediator_.attack(attackerId, targetId);
}

std::string GameFacade::collectResource(int unitId, int x, int y) {
    return mediator_.collectResource(unitId, x, y);
}

std::string GameFacade::distributeResources(int unitId, int amount) {
    return mediator_.distributeResources(unitId, amount);
}

std::string GameFacade::heal(int targetUnitId, int healerOrBuildingId) {
    return mediator_.heal(targetUnitId, healerOrBuildingId);
}

std::string GameFacade::buildBuilding(const std::string& buildingType, int x, int y) {
    return mediator_.buildBuilding(buildingType, x, y);
}

std::string GameFacade::research(const std::string& techName) {
    return mediator_.research(techName);
}

std::string GameFacade::getStats() const {
    return mediator_.getStats();
}

std::string GameFacade::nextTurn() {
    return mediator_.nextTurn();
}

std::string GameFacade::getHelp() const {
    return "Доступные команды:\n"
        "  create unit <type> at <x>,<y>              - создать юнита (archer, crossbowman, swordsman, spearman, griffin, phoenix)\n"
        "  produce unit <type> from <bldId> at <x>,<y> - нанять юнита в казарме\n"
        "  move unit <id> to <x>,<y>                  - переместить юнита\n"
        "  attack unit <id> target <targetId>         - атаковать цель\n"
        "  collect unit <id> at <x>,<y>               - собрать ресурс/объект рядом\n"
        "  distribute <amount> to <unitId>            - передать ресурсы базы юниту\n"
        "  heal unit <targetId> by <sourceId>         - вылечить юнита (от лазарета или союзника)\n"
        "  build <type> at <x>,<y>                    - построить здание (barracks, academy, infirmary)\n"
        "  research <tech>                            - изучить улучшение (forging, plating)\n"
        "  set_logger <console|file [file]|null>      - переключить приемник логов\n"
        "  set_format <text|json|csv>                 - переключить формат логов\n"
        "  stats                                      - показать статистику базы, зданий и юнитов\n"
        "  turn                                       - завершить ход\n"
        "  exit                                       - выход из игры";
}
