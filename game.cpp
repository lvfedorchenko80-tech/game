#include <iostream>
#include <memory>
#include <string>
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

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    runLab2Demo();

    std::cout << "RPG: Работа №3\n";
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
