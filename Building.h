#pragma once
#include <string>
#include "Attributes.h"

class Building {
private:
    static int nextId_;
    int id_;
    std::string type_;
    int x_;
    int y_;
    Health health_;
    char symbol_;

public:
    Building(std::string type, int x, int y, int hp, char symbol);
    virtual ~Building() = default;

    int getId() const { return id_; }
    const std::string& getType() const { return type_; }
    int getX() const { return x_; }
    int getY() const { return y_; }
    char getSymbol() const { return symbol_; }
    const Health& getHealth() const { return health_; }
};

