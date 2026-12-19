// Terrain.cpp
#include "Terrain.h"
#include <iostream>

TerrainProxy::TerrainProxy(const Terrain* realTerrain, bool enableLogging)
    : realTerrain_(realTerrain), enableLogging_(enableLogging), logger_(nullptr) {
}

std::string TerrainProxy::makeKey(const Unit& unit) const {
    return unit.getType() + "_" + unit.getCategory();
}

std::string TerrainProxy::getName() const {
    return realTerrain_->getName();
}

char TerrainProxy::getSymbol() const {
    return realTerrain_->getSymbol();
}

bool TerrainProxy::canPass(const Unit& unit) const {
    std::string key = makeKey(unit);
    auto it = passCache_.find(key);
    bool allowed = false;

    if (it != passCache_.end()) {
        allowed = it->second;
    }
    else {
        allowed = realTerrain_->canPass(unit);
        passCache_[key] = allowed;
    }

    if (enableLogging_) {
        if (logger_) {
            logger_->log(LogEvent("INFO", "ENV",
                "Terrain '" + realTerrain_->getName() + "' pass check for " + unit.getType()
                + " (ID=" + std::to_string(unit.getId()) + "): " + (allowed ? "ALLOWED" : "DENIED")));
        }
        else {
            std::cout << "[TerrainProxy] Ïðîâåðêà ïðîõîäà (" << realTerrain_->getName()
                << ") äëÿ " << unit.getType() << " (ID=" << unit.getId() << "): "
                << (allowed ? "ÐÀÇÐÅØÅÍÎ" : "ÇÀÏÐÅÙÅÍÎ") << "\n";
        }
    }
    return allowed;
}

double TerrainProxy::getSpeedMultiplier(const Unit& unit) const {
    if (!canPass(unit)) return 1.0;
    return realTerrain_->getSpeedMultiplier(unit);
}

int TerrainProxy::getDefenseBonus(const Unit& unit) const {
    std::string key = makeKey(unit);
    auto it = defenseCache_.find(key);
    if (it != defenseCache_.end()) {
        return it->second;
    }
    int bonus = realTerrain_->getDefenseBonus(unit);
    defenseCache_[key] = bonus;
    return bonus;
}
