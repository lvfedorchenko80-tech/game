#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include "GameField.h"
#include "Factories.h"
#include <windows.h>

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << " MMO RPG\n";

    int width, height;
    size_t maxUnits;

    std::cout << "Введите ширину поля: ";
    std::cin >> width;
    std::cout << "Введите высоту поля: ";
    std::cin >> height;
    std::cout << "Введите лимит юнитов: ";
    std::cin >> maxUnits;

    if (width <= 0 || height <= 0) {
        std::cout << "Некорректные размеры. Используем 5x5 по умолчанию.\n";
        width = 5;
        height = 5;
    }

    GameField field(width, height, maxUnits);
    std::cout << "\nПоле успешно создано!\n";
    field.print();

    ArcherFactory archerFact;
    CrossbowmanFactory crossbowFact;
    SwordsmanFactory swordFact;
    SpearmanFactory spearFact;
    GriffinFactory griffinFact;
    PhoenixFactory phoenixFact;

    while (true) {
        std::cout << "\n1 - Добавить юнит\n";
        std::cout << "2 - Переместить юнит\n";
        std::cout << "3 - Удалить юнит\n";
        std::cout << "0 - Запустить демонстрационные сценарии\n";
        std::cout << "Ваш выбор: ";

        int choice;
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            std::cout << "Выберите юнита:\n";
            std::cout << "1-Лучник, 2-Арбалетчик\n";
            std::cout << "3-Мечник, 4-Копейщик\n";
            std::cout << "5-Грифон, 6-Феникс\n";
            int typeChoice;
            std::cin >> typeChoice;

            int x, y;
            std::cout << "Введите координаты X (0.." << width - 1 << ") и Y (0.." << height - 1 << "): ";
            std::cin >> x >> y;

            if (x < 0 || x >= width || y < 0 || y >= height) {
                std::cout << "Ошибка: координаты вне границ поля.\n";
                continue;
            }

            UnitFactory* selectedFactory = nullptr;
            switch (typeChoice) {
            case 1: selectedFactory = &archerFact; break;
            case 2: selectedFactory = &crossbowFact; break;
            case 3: selectedFactory = &swordFact; break;
            case 4: selectedFactory = &spearFact; break;
            case 5: selectedFactory = &griffinFact; break;
            case 6: selectedFactory = &phoenixFact; break;
            default: std::cout << "Неверный тип.\n"; continue;
            }

            if (field.spawnUnit(*selectedFactory, x, y)) {
                std::cout << "Успешно добавлен: " << field.getUnit(x, y)->getType() << "\n";
            }
            else {
                std::cout << "Не удалось добавить (клетка занята или достигнут лимит юнитов).\n";
            }
            field.print();
        }
        else if (choice == 2) {
            int oldX, oldY, newX, newY;
            std::cout << "Введите текущие координаты юнита (X Y): ";
            std::cin >> oldX >> oldY;
            std::cout << "Введите новые координаты юнита (X Y): ";
            std::cin >> newX >> newY;

            if (field.moveUnit(oldX, oldY, newX, newY)) {
                std::cout << "Перемещение выполнено.\n";
            }
            else {
                std::cout << "Ошибка перемещения (юнит не найден, выход за границы или клетка занята).\n";
            }
            field.print();
        }
        else if (choice == 3) {
            int x, y;
            std::cout << "Введите координаты юнита для удаления (X Y): ";
            std::cin >> x >> y;
            field.removeUnit(x, y);
            std::cout << "Операция удаления выполнена.\n";
            field.print();
        }
    }

    if (field.empty()) {
        std::cout << "\nПоле пустое — автоматически заполняем его через фабрики для демонстрации...\n";
        field.spawnUnit(archerFact, 0, 0);
        field.spawnUnit(swordFact, 1, 1);
        field.spawnUnit(phoenixFact, 2, 2);
        field.print();
    }

    std::cout << "\nСценарий 1: Глубокое копирование и проверка независимости\n";
    GameField copyField = field;
    field.clear();
    std::cout << "Оригинальное поле очищено (пусто: " << (field.empty() ? "да" : "нет") << ").\n";
    std::cout << "Глубокая копия сохранила юнитов (количество: " << copyField.size() << "):\n";
    copyField.print();

    std::cout << "\nСценарий 2: Обход итератором и массовое усиление атаки (+15 к урону)\n";
    int attackBonus = 15;
    for (Unit* u : copyField) {
        int atkBefore = u->getAttack().getValue();
        u->buffAttack(attackBonus);
        int atkAfter = u->getAttack().getValue();

        std::cout << "- " << u->getType() << " на (" << u->getX() << "," << u->getY() << ")"
            << " | HP: " << u->getHealth().getValue()
            << " | Броня: " << u->getArmor().getValue()
            << " | Атака: " << atkBefore << " -> " << atkAfter << "\n";
    }

    std::cout << "\nСценарий 3: Семантика перемещения \n";
    GameField movedField = std::move(copyField);
    std::cout << "Юнитов в старом поле после move: " << copyField.size() << "\n";
    std::cout << "Юнитов в новом поле после move: " << movedField.size() << "\n";
    movedField.print();

    std::cout << "\nВыполнено.\n";
    return 0;
}