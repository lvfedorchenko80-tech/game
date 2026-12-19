// TerrainMap.h
#pragma once
#include <vector>
#include <memory>
#include "Terrain.h"
#include "NeutralObjects.h"
#include "ILogger.h"

class TerrainMap {
private:
    int width_;
    int height_;
    PlainsTerrain plains_;
    std::vector<std::vector<std::unique_ptr<TerrainProxy>>> grid_;
    std::vector<std::vector<std::unique_ptr<NeutralObject>>> neutrals_;

    bool inBounds(int x, int y) const;

public:
    TerrainMap(int width, int height);

    void setLogger(std::shared_ptr<ILogger> logger);

    void setTerrain(int x, int y, const Terrain* terrainType, bool enableLog = true);
    const TerrainProxy* getTerrainAt(int x, int y) const;

    void setNeutralObject(int x, int y, std::unique_ptr<NeutralObject> obj);
    NeutralObject* getNeutralObjectAt(int x, int y) const;
};
