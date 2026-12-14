#include "GameMediator.h"
#include <sstream>
#include <algorithm>
#include <cctype>
#include <cmath>

GameMediator::GameMediator(GameField& field, Base& base)
    : field_(field), base_(base) {
    factories_["archer"] = std::unique_ptr<UnitFactory>(new ArcherFactory());
    factories_["crossbowman"] = std::unique_ptr<UnitFactory>(new CrossbowmanFactory());
    factories_["swordsman"] = std::unique_ptr<UnitFactory>(new SwordsmanFactory());
    factories_["spearman"] = std::unique_ptr<UnitFactory>(new SpearmanFactory());
    factories_["griffin"] = std::unique_ptr<UnitFactory>(new GriffinFactory());
    factories_["phoenix"] = std::unique_ptr<UnitFactory>(new PhoenixFactory());
}

std::string GameMediator::normalize(const std::string& s) const {
    std::string res = s;
    std::transform(res.begin(), res.end(), res.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return res;
}

int GameMediator::getUnitCost(const std::string& unitKey) const {
    if (unitKey == "archer") return 50;
    if (unitKey == "crossbowman") return 70;
    if (unitKey == "swordsman") return 60;
    if (unitKey == "spearman") return 55;
    if (unitKey == "griffin") return 100;
    if (unitKey == "phoenix") return 130;
    return -1;
}

int GameMediator::getBuildingCost(const std::string& buildKey) const {
    if (buildKey == "barracks") return 80;
    if (buildKey == "academy") return 100;
    if (buildKey == "infirmary") return 70;
    return -1;
}

int GameMediator::getTechCost(const std::string& techKey) const {
    if (techKey == "forging") return 60;
    if (techKey == "plating") return 60;
    return -1;
}

void GameMediator::applyResearchedTechs(Unit* unit) const {
    if (!unit) return;
    if (base_.hasTech("forging")) unit->buffAttack(5);
    if (base_.hasTech("plating")) unit->buffArmor(5);
}

std::string GameMediator::createUnit(const std::string& unitType, int x, int y) {
    std::string key = normalize(unitType);
    auto it = factories_.find(key);
    if (it == factories_.end()) {
        return "Ошибка: неизвестный тип юнита '" + unitType + "'. Доступны: archer, crossbowman, swordsman, spearman, griffin, phoenix.";
    }
    int cost = getUnitCost(key);
    if (base_.getResources() < cost) {
        return "Ошибка: недостаточно ресурсов базы (нужно " + std::to_string(cost) + ", есть " + std::to_string(base_.getResources()) + ").";
    }
    if (base_.getActiveUnitCount() >= base_.getMaxUnits()) {
        return "Ошибка: достигнут лимит юнитов базы.";
    }

    Unit* created = base_.createUnit(*it->second, field_, x, y);
    if (!created) {
        return "Ошибка: не удалось создать юнита на (" + std::to_string(x) + "," + std::to_string(y) + ") — клетка занята, вне поля или непроходима.";
    }

    base_.spendResources(cost);
    applyResearchedTechs(created);
    return "Создан юнит " + created->getType() + " (ID=" + std::to_string(created->getId())
        + ") на (" + std::to_string(x) + "," + std::to_string(y) + "). Списано ресурсов: " + std::to_string(cost) + ".";
}

std::string GameMediator::produceUnit(int buildingId, const std::string& unitType, int x, int y) {
    Building* targetBuilding = nullptr;
    for (const auto& b : base_.getBuildings()) {
        if (b && b->getId() == buildingId) {
            targetBuilding = b.get();
            break;
        }
    }
    if (!targetBuilding) {
        return "Ошибка: здание с ID=" + std::to_string(buildingId) + " не найдено.";
    }
    if (targetBuilding->getType() != "Казарма") {
        return "Ошибка: производить юнитов может только Казарма (barracks).";
    }
    if (std::abs(targetBuilding->getX() - x) > 1 || std::abs(targetBuilding->getY() - y) > 1) {
        return "Ошибка: точка спавна (" + std::to_string(x) + "," + std::to_string(y) + ") должна быть соседней с казармой.";
    }
    return createUnit(unitType, x, y);
}

std::string GameMediator::moveUnit(int unitId, int newX, int newY) {
    Unit* u = field_.getUnitById(unitId);
    if (!u) {
        return "Ошибка: юнит с ID=" + std::to_string(unitId) + " не найден на поле.";
    }
    int oldX = u->getX();
    int oldY = u->getY();
    if (!field_.moveUnit(oldX, oldY, newX, newY)) {
        return "Ошибка: перемещение в (" + std::to_string(newX) + "," + std::to_string(newY) + ") невозможно.";
    }
    if (!field_.getUnitById(unitId)) {
        return "Юнит ID=" + std::to_string(unitId) + " переместился на (" + std::to_string(newX) + "," + std::to_string(newY) + ") и погиб!";
    }
    return "Юнит " + u->getType() + " (ID=" + std::to_string(unitId) + ") перемещён на (" + std::to_string(newX) + "," + std::to_string(newY) + ").";
}

std::string GameMediator::attack(int attackerId, int targetId) {
    Unit* attacker = field_.getUnitById(attackerId);
    Unit* target = field_.getUnitById(targetId);
    if (!attacker) return "Ошибка: атакующий юнит ID=" + std::to_string(attackerId) + " не найден.";
    if (!target) return "Ошибка: цель ID=" + std::to_string(targetId) + " не найдена.";
    if (attacker == target) return "Ошибка: юнит не может атаковать сам себя.";

    int dist = std::abs(attacker->getX() - target->getX()) + std::abs(attacker->getY() - target->getY());
    int maxRange = (attacker->getCategory() == "Ranged") ? 4 : 1;
    if (dist > maxRange) {
        return "Ошибка: цель вне радиуса атаки (дистанция " + std::to_string(dist) + ", макс. " + std::to_string(maxRange) + ").";
    }

    int tx = target->getX();
    int ty = target->getY();
    std::string targetName = target->getType();
    field_.combat(attacker->getX(), attacker->getY(), tx, ty);

    Unit* afterTarget = field_.getUnitById(targetId);
    if (!afterTarget) {
        return attacker->getType() + " (ID=" + std::to_string(attackerId) + ") уничтожил " + targetName + " (ID=" + std::to_string(targetId) + ")!";
    }
    return attacker->getType() + " (ID=" + std::to_string(attackerId) + ") атаковал " + targetName
        + " (ID=" + std::to_string(targetId) + "). Осталось HP: " + std::to_string(afterTarget->getHealth().getValue()) + ".";
}

std::string GameMediator::collectResource(int unitId, int x, int y) {
    Unit* u = field_.getUnitById(unitId);
    if (!u) return "Ошибка: юнит ID=" + std::to_string(unitId) + " не найден.";
    if (std::abs(u->getX() - x) > 1 || std::abs(u->getY() - y) > 1) {
        return "Ошибка: юнит слишком далеко от клетки (" + std::to_string(x) + "," + std::to_string(y) + ").";
    }
    NeutralObject* obj = field_.getMap().getNeutralObjectAt(x, y);
    if (!obj || obj->isConsumed()) {
        return "Ошибка: на клетке (" + std::to_string(x) + "," + std::to_string(y) + ") нет активного объекта.";
    }
    int beforeRes = u->getResources();
    *u += *obj;
    int gained = u->getResources() - beforeRes;
    if (gained > 0) {
        base_.addResources(gained);
        return "Юнит ID=" + std::to_string(unitId) + " собрал " + std::to_string(gained) + " ресурсов и передал на базу.";
    }
    if (!u->isAlive()) {
        field_.removeUnit(u->getX(), u->getY());
        return "Юнит ID=" + std::to_string(unitId) + " активировал объект и погиб.";
    }
    return "Юнит ID=" + std::to_string(unitId) + " взаимодействовал с объектом '" + obj->getName() + "'.";
}

std::string GameMediator::distributeResources(int unitId, int amount) {
    if (amount <= 0) return "Ошибка: количество ресурсов должно быть > 0.";
    Unit* u = field_.getUnitById(unitId);
    if (!u) return "Ошибка: юнит ID=" + std::to_string(unitId) + " не найден.";
    if (!base_.spendResources(amount)) {
        return "Ошибка: на базе недостаточно ресурсов.";
    }
    u->addResources(amount);
    return "База выделила " + std::to_string(amount) + " ресурсов юниту ID=" + std::to_string(unitId) + ".";
}

std::string GameMediator::heal(int targetUnitId, int healerOrBuildingId) {
    Unit* target = field_.getUnitById(targetUnitId);
    if (!target) return "Ошибка: целевой юнит ID=" + std::to_string(targetUnitId) + " не найден.";

    for (const auto& b : base_.getBuildings()) {
        if (b && b->getId() == healerOrBuildingId) {
            if (b->getType() != "Лазарет") {
                return "Ошибка: здание ID=" + std::to_string(healerOrBuildingId) + " не умеет лечить.";
            }
            if (std::abs(b->getX() - target->getX()) > 2 || std::abs(b->getY() - target->getY()) > 2) {
                return "Ошибка: юнит слишком далеко от Лазарета (макс. дистанция 2).";
            }
            target->heal(35);
            return "Лазарет (ID=" + std::to_string(healerOrBuildingId) + ") восстановил HP юниту ID="
                + std::to_string(targetUnitId) + " до " + std::to_string(target->getHealth().getValue()) + ".";
        }
    }

    Unit* healer = field_.getUnitById(healerOrBuildingId);
    if (!healer) return "Ошибка: лекарь/здание с ID=" + std::to_string(healerOrBuildingId) + " не найдены.";
    if (std::abs(healer->getX() - target->getX()) > 1 || std::abs(healer->getY() - target->getY()) > 1) {
        return "Ошибка: юниты должны стоять рядом для лечения.";
    }
    int healPower = (healer->getType() == "Феникс") ? 40 : 20;
    target->heal(healPower);
    return healer->getType() + " (ID=" + std::to_string(healerOrBuildingId) + ") вылечил юнита ID="
        + std::to_string(targetUnitId) + " (+" + std::to_string(healPower) + " HP).";
}

std::string GameMediator::buildBuilding(const std::string& buildingType, int x, int y) {
    std::string key = normalize(buildingType);
    int cost = getBuildingCost(key);
    if (cost < 0) {
        return "Ошибка: неизвестный тип здания '" + buildingType + "'. Доступны: barracks, academy, infirmary.";
    }
    if (!field_.isCellFreeForBuilding(x, y)) {
        return "Ошибка: клетка (" + std::to_string(x) + "," + std::to_string(y) + ") занята, вне карты или является горами.";
    }
    if (!base_.spendResources(cost)) {
        return "Ошибка: недостаточно ресурсов для постройки (нужно " + std::to_string(cost) + ").";
    }
    std::string rusName = (key == "barracks") ? "Казарма" : (key == "academy" ? "Академия" : "Лазарет");
    char sym = (key == "barracks") ? 'K' : (key == "academy" ? 'U' : 'H');
    Building* b = base_.addBuilding(BuildingPtr(new Building(rusName, x, y, 250, sym)));
    return "Построено здание '" + rusName + "' (ID=" + std::to_string(b->getId())
        + ") на (" + std::to_string(x) + "," + std::to_string(y) + "). Списано ресурсов: " + std::to_string(cost) + ".";
}
std::string GameMediator::research(const std::string& techName) {
    std::string key = normalize(techName);
    int cost = getTechCost(key);
    if (cost < 0) {
        return "Ошибка: неизвестная технология '" + techName + "'. Доступны: forging (+5 атаки), plating (+5 брони).";
    }
    bool hasAcademy = false;
    for (const auto& b : base_.getBuildings()) {
        if (b && b->getType() == "Академия") {
            hasAcademy = true;
            break;
        }
    }
    if (!hasAcademy) {
        return "Ошибка: для исследований требуется построить Академию (build academy at x,y).";
    }
    if (base_.hasTech(key)) {
        return "Ошибка: технология '" + key + "' уже изучена.";
    }
    if (!base_.spendResources(cost)) {
        return "Ошибка: недостаточно ресурсов для исследования (нужно " + std::to_string(cost) + ").";
    }
    base_.addTech(key);
    for (Unit* u : field_) {
        if (key == "forging") u->buffAttack(5);
        else if (key == "plating") u->buffArmor(5);
    }
    return "Технология '" + key + "' изучена! Все текущие и будущие юниты получили бонус.";
}
std::string GameMediator::getStats() const {
    std::ostringstream oss;
    oss << "=== СТАТИСТИКА ИГРЫ ===\n"
        << "База (" << base_.getX() << "," << base_.getY() << "): HP=" << base_.getHealth().getValue()
        << ", Ресурсы=" << base_.getResources()
        << ", Юниты=" << base_.getActiveUnitCount() << "/" << base_.getMaxUnits() << "\n";
    oss << "Здания (" << base_.getBuildings().size() << "): ";
    if (base_.getBuildings().empty()) oss << "нет";
    for (const auto& b : base_.getBuildings()) {
        oss << "[" << b->getType() << " ID=" << b->getId() << " (" << b->getX() << "," << b->getY() << ")] ";
    }
    oss << "\nТехнологии: ";
    if (base_.getTechs().empty()) oss << "нет";
    for (const auto& t : base_.getTechs()) oss << t << " ";
    oss << "\nАктивные юниты:\n";
    for (Unit* u : field_) {
        oss << "  ID=" << u->getId() << " | " << u->getType() << " (" << u->getCategory() << ")"
            << " | Поз: (" << u->getX() << "," << u->getY() << ")"
            << " | HP: " << u->getHealth().getValue() << "/" << u->getHealth().getMaxValue()
            << " | Атака: " << u->getAttack().getValue()
            << " | Броня: " << u->getArmor().getValue()
            << " | Рес: " << u->getResources() << "\n";
    }
    return oss.str();
}
std::string GameMediator::nextTurn() {
    field_.nextTurn();
    return "Ход завершён. Длительность временных эффектов обновлена.";
}