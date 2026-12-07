#include <iostream>
#include <memory>
#include <windows.h>
#include "GameField.h"
#include "Factories.h"
#include "Base.h"
#include "Terrain.h"
#include "NeutralObjects.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "=== MMO RPG: Работа №2 (База, окружение и взаимодействие) ===\n\n";

    GameField field(8, 6, 10);

    
    ForestTerrain forest;
    SwampTerrain swamp;
    MountainTerrain mountain;

    field.getMap().setTerrain(2, 1, &forest, true);
    field.getMap().setTerrain(3, 2, &swamp, true);
    field.getMap().setTerrain(4, 3, &mountain, true);

    // 2. Размещение 4 нейтральных объектов
    field.getMap().setNeutralObject(1, 2, std::make_unique<TreasureChest>(100));
    field.getMap().setNeutralObject(2, 1, std::make_unique<Altar>());          // Алтарь в лесу
    field.getMap().setNeutralObject(5, 1, std::make_unique<EnergySource>(50));
    field.getMap().setNeutralObject(4, 2, std::make_unique<Trap>(200));        // Смертельная ловушка

    // 3. Сценарий 1: Создание базы и найм юнитов через прежние фабрики
    std::cout << "--- Сценарий 1: База и фабрики ---\n";
    Base base(0, 0, 500, 10, 300, 3); // Лимит базы: 3 юнита
    field.setBase(&base);

    ArcherFactory archerFact;
    SwordsmanFactory swordFact;
    PhoenixFactory phoenixFact;

    Unit* archer = base.createUnit(archerFact, field, 1, 0);
    Unit* swordsman = base.createUnit(swordFact, field, 0, 1);
    Unit* phoenix = base.createUnit(phoenixFact, field, 2, 0);

    // Попытка превысить лимит базы
    base.createUnit(archerFact, field, 3, 0);
    field.print();

    // 4. Сценарий 2: Перемещение по ландшафту с проверкой TerrainProxy
    std::cout << "\n--- Сценарий 2: Ландшафт и TerrainProxy ---\n";
    if (!field.moveUnit(0, 1, 3, 2)) {
        std::cout << "Мечник остался на (" << swordsman->getX() << "," << swordsman->getY() << ")\n";
    }
    field.moveUnit(2, 0, 4, 3);

    // 5. Сценарий 3: Нейтральные объекты, Strategy (с длительностью баффа) и бой юнитов
    std::cout << "\n--- Сценарий 3: Нейтральные объекты и Strategy ---\n";
    field.moveUnit(1, 0, 1, 2); // Сундук
    field.moveUnit(1, 2, 2, 1); // Алтарь -> RangedEmpowerStrategy (+15 атаки на 3 хода)
    std::cout << "Атака лучника после Алтаря: " << archer->getAttack().getValue()
        << " (осталось ходов баффа: " << archer->getBuffDuration() << ")"
        << ", ресурсы: " << archer->getResources() << "\n";

    field.getMap().setNeutralObject(1, 1, std::make_unique<Altar>());
    field.moveUnit(0, 1, 1, 1); // Алтарь -> MeleeEmpowerStrategy (+10 брони, +5 атаки)
    std::cout << "Броня мечника после Алтаря: " << swordsman->getArmor().getValue() << "\n";

    // Бой между лучником (2, 1) и мечником (1, 1)
    field.combat(2, 1, 1, 1);
    std::cout << "HP мечника после атаки: " << swordsman->getHealth().getValue() << "\n";

    // Лечение мечника у Источника (5, 1) без превышения максимума
    field.moveUnit(1, 1, 5, 1);
    field.print();

    // 6. Сценарий 4: Гибель юнита и однократное освобождение лимита базы (Observer)
    std::cout << "\n--- Сценарий 4: Смертельная ловушка и Observer ---\n";
    field.moveUnit(2, 1, 4, 2); // Ловушка -> гибель лучника -> уведомление базы
    std::cout << "Активных юнитов у базы: " << base.getActiveUnitCount() << "/" << base.getMaxUnits() << "\n";

    // 7. Проверка сценариев из Работы №1 (глубокое копирование и итератор)
    std::cout << "\n--- Проверка совместимости с Работой №1 (Копирование и итератор) ---\n";
    GameField copyField = field;
    field.clear();
    std::cout << "Юнитов в оригинале после clear(): " << field.size()
        << " | Юнитов в копии: " << copyField.size() << "\n";
    for (Unit* u : copyField) {
        std::cout << " * " << u->getType() << " на (" << u->getX() << "," << u->getY() << ")\n";
    }

    return 0;
}
