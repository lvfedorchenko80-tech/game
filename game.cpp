// game.cpp
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <windows.h>
#include "GameField.h"
#include "Factories.h"
#include "Base.h"
#include "Terrain.h"
#include "NeutralObjects.h"
#include "GameFacade.h"

void runLab2Demo() {
    std::cout << "Демонстрация работ 1, 2 \n";
    GameField field(8, 6, 10);

    ForestTerrain forest;
    SwampTerrain swamp;
    MountainTerrain mountain;

    field.getMap().setTerrain(2, 1, &forest, true);
    field.getMap().setTerrain(3, 2, &swamp, true);
    field.getMap().setTerrain(4, 3, &mountain, true);

    field.getMap().setNeutralObject(1, 2, std::make_unique<TreasureChest>(100));
    field.getMap().setNeutralObject(2, 1, std::make_unique<Altar>());
    field.getMap().setNeutralObject(5, 1, std::make_unique<EnergySource>(50));
    field.getMap().setNeutralObject(4, 2, std::make_unique<Trap>(200));

    Base base(0, 0, 500, 10, 300, 3);
    field.setBase(&base);

    ArcherFactory archerFact;
    SwordsmanFactory swordFact;
    PhoenixFactory phoenixFact;

    base.createUnit(archerFact, field, 1, 0);
    base.createUnit(swordFact, field, 0, 1);
    base.createUnit(phoenixFact, field, 2, 0);

    field.moveUnit(0, 1, 3, 2);
    field.moveUnit(2, 0, 4, 3);
    field.moveUnit(1, 0, 1, 2);
    field.moveUnit(1, 2, 2, 1);

    GameField copyField = field;
    field.clear();
    base.clearUnits();
    std::cout << "Юнитов в копии после clear(): " << copyField.size() << "\n\n";
}

void runLab4Demo() {
    std::cout << "Демонстрация работы №4: Полиморфизм и логирование\n";
    GameField field(8, 6, 12);
    ForestTerrain forest;
    field.getMap().setTerrain(1, 1, &forest, true);
    field.getMap().setNeutralObject(2, 1, std::make_unique<TreasureChest>(50));

    Base base(0, 0, 500, 10, 500, 6);
    field.setBase(&base);

    GameFacade facade(field, base);

    
    std::cout << "\nСценарий 1: Консоль + Text\n";
    std::cout << facade.processInput("set_logger console") << "\n";
    std::cout << facade.processInput("set_format text") << "\n";
    std::cout << facade.processInput("create unit archer at 1,0") << "\n";
    std::cout << facade.processInput("create unit swordsman at 2,0") << "\n";

    int archerId = 0;
    int swordId = 0;
    if (base.getOwnedUnits().size() >= 2) {
        archerId = base.getOwnedUnits()[0]->getId();
        swordId = base.getOwnedUnits()[1]->getId();

        std::cout << facade.processInput("move unit " + std::to_string(archerId) + " to 1,1") << "\n";
        std::cout << facade.processInput("attack unit " + std::to_string(archerId) + " target " + std::to_string(swordId)) << "\n";
    }

    std::cout << "\nСценарий 2: Файл (game_log.json) + JSON\n";
    std::cout << facade.processInput("set_logger file game_log.json") << "\n";
    std::cout << facade.processInput("set_format json") << "\n";
    std::cout << facade.processInput("build barracks at 0,1") << "\n";

    std::cout << "\nСценарий 3: NullLogger и возврат в консоль\n";
    std::cout << facade.processInput("set_logger null") << "\n";
    std::cout << facade.processInput("create unit spearman at 3,0") << "\n";
    std::cout << facade.processInput("set_logger console") << "\n";
    std::cout << facade.processInput("set_format text") << "\n";
    std::cout << facade.processInput("stats") << "\n";

    std::cout << "\nСценарий 4: Переключение CSV -> Text на лету\n";
    std::cout << facade.processInput("set_format csv") << "\n";
    if (archerId > 0) {
        std::cout << facade.processInput("collect unit " + std::to_string(archerId) + " at 2,1") << "\n";
    }
    std::cout << facade.processInput("set_format text") << "\n";
    if (archerId > 0) {
        std::cout << facade.processInput("move unit " + std::to_string(archerId) + " to 1,2") << "\n";
    }

    std::stringstream ssBase;
    ssBase << base;
    std::unique_ptr<Base> parsedBase = Base::parse(ssBase);
    std::cout << "\n[Тест сериализации Base] Было ресурсов: " << base.getResources()
        << ", прочитано: " << parsedBase->getResources() << "\n";

    if (!base.getOwnedUnits().empty()) {
        std::stringstream ssUnit;
        ssUnit << *base.getOwnedUnits()[0];
        std::unique_ptr<Unit> parsedUnit(Unit::parse(ssUnit));
        std::cout << "[Тест сериализации Unit] Тип: " << parsedUnit->getType()
            << ", HP: " << parsedUnit->getHealth().getValue() << "\n";
    }

    GameField fieldCopy = field;
    Unit* copiedUnit = fieldCopy.getUnitById(archerId);
    Unit* origUnit = field.getUnitById(archerId);
    if (copiedUnit && origUnit) {
        copiedUnit->buffAttack(50);
        std::cout << "[Тест глубокого копирования] Атака оригинала: " << origUnit->getAttack().getValue()
            << ", атака копии: " << copiedUnit->getAttack().getValue() << "\n";
    }

    try {
        std::stringstream badStream("InvalidData 123");
        Base::parse(badStream);
    }
    catch (const std::exception& ex) {
        std::cout << "[Тест валидации parse()] Перехвачена ожидаемая ошибка: " << ex.what() << "\n\n";
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    runLab2Demo();
    runLab4Demo();

    std::cout << "RPG: Работа №4 (Интерактивный режим)\n";
    GameField field(8, 6, 12);

    ForestTerrain forest;
    SwampTerrain swamp;
    MountainTerrain mountain;

    field.getMap().setTerrain(2, 1, &forest, false);
    field.getMap().setTerrain(3, 2, &swamp, false);
    field.getMap().setTerrain(4, 3, &mountain, false);

    field.getMap().setNeutralObject(1, 2, std::make_unique<TreasureChest>(100));
    field.getMap().setNeutralObject(2, 1, std::make_unique<Altar>());
    field.getMap().setNeutralObject(5, 1, std::make_unique<EnergySource>(50));
    field.getMap().setNeutralObject(4, 2, std::make_unique<Trap>(200));

    Base base(0, 0, 500, 10, 400, 6);
    field.setBase(&base);

    GameFacade facade(field, base);
    std::cout << facade.getHelp() << "\n\n";
    field.print();

    std::string line;
    while (facade.isRunning()) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        std::string response = facade.processInput(line);
        if (!response.empty()) {
            std::cout << response << "\n";
        }
        if (facade.isRunning()) {
            field.print();
        }
    }

    return 0;
}
