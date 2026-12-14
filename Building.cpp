#include "Building.h"
#include <utility>

int Building::nextId_ = 1;

Building::Building(std::string type, int x, int y, int hp, char symbol)
    : id_(nextId_++), type_(std::move(type)), x_(x), y_(y), health_(hp), symbol_(symbol) {
}
