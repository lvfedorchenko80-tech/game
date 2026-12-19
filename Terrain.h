// Terrain.h
#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "Unit.h"
#include "ILogger.h"

class Terrain {
public:
    virtual ~Terrain() = default;
    virtual std::string getName() const = 0;
    virtual char getSymbol() const = 0;
    virtual bool canPass(const Unit& unit) const = 0;
    virtual double getSpeedMultiplier(const Unit& unit) const = 0;
    virtual int getDefenseBonus(const Unit& unit) const = 0;
};

class PlainsTerrain : public Terrain {
public:
    std::string getName() const override { return "Равнина"; }
    char getSymbol() const override { return '.'; }
    bool canPass(const Unit& unit) const override { return true; }
    double getSpeedMultiplier(const Unit& unit) const override { return 1.0; }
    int getDefenseBonus(const Unit& unit) const override { return 0; }
};

class ForestTerrain : public Terrain {
public:
    std::string getName() const override { return "Лес"; }
    char getSymbol() const override { return '*'; }
    bool canPass(const Unit& unit) const override { return true; }
    double getSpeedMultiplier(const Unit& unit) const override {
        return unit.getCategory() == "Flying" ? 1.0 : 0.7;
    }
    int getDefenseBonus(const Unit& unit) const override {
        return unit.getCategory() == "Ranged" ? 5 : 2;
    }
};

class SwampTerrain : public Terrain {
public:
    std::string getName() const override { return "Болото"; }
    char getSymbol() const override { return '~'; }
    bool canPass(const Unit& unit) const override {
        return unit.getType() != "Мечник";
    }
    double getSpeedMultiplier(const Unit& unit) const override {
        return unit.getCategory() == "Flying" ? 1.0 : 0.5;
    }
    int getDefenseBonus(const Unit& unit) const override { return 0; }
};

class MountainTerrain : public Terrain {
public:
    std::string getName() const override { return "Горы"; }
    char getSymbol() const override { return '^'; }
    bool canPass(const Unit& unit) const override {
        return unit.getCategory() == "Flying";
    }
    double getSpeedMultiplier(const Unit& unit) const override { return 1.0; }
    int getDefenseBonus(const Unit& unit) const override { return 4; }
};

class TerrainProxy : public Terrain {
private:
    const Terrain* realTerrain_;
    bool enableLogging_;
    std::shared_ptr<ILogger> logger_;
    mutable std::unordered_map<std::string, bool> passCache_;
    mutable std::unordered_map<std::string, int> defenseCache_;

    std::string makeKey(const Unit& unit) const;
public:
    explicit TerrainProxy(const Terrain* realTerrain, bool enableLogging = true);

    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }
    std::string getName() const override;
    char getSymbol() const override;
    bool canPass(const Unit& unit) const override;
    double getSpeedMultiplier(const Unit& unit) const override;
    int getDefenseBonus(const Unit& unit) const override;
};
