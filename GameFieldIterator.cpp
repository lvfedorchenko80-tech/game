#include "GameFieldIterator.h"
#include "Unit.h"

GameFieldIterator::GameFieldIterator(Unit** p, Unit** e) : ptr(p), end(e) {
    skipEmpty();
}

void GameFieldIterator::skipEmpty() {
    while (ptr != end && *ptr == nullptr) {
        ++ptr;
    }
}

Unit* GameFieldIterator::operator*() const {
    return *ptr;
}

GameFieldIterator& GameFieldIterator::operator++() {
    ++ptr;
    skipEmpty();
    return *this;
}

bool GameFieldIterator::operator!=(const GameFieldIterator& other) const {
    return ptr != other.ptr;
}