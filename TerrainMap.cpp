// TerrainMap.cpp
#include "TerrainMap.h"

TerrainMap::TerrainMap(int width, int height)
    : width_(width), height_(height) {
    grid_.resize(height_);
    neutrals_.resize(height_);
    for (int y = 0; y < height_; ++y) {
        grid_[y].resize(width_);
        neutrals_[y].resize(width_);
        for (int x = 0; x < width_; ++x) {
            grid_[y][x] = std::make_unique<TerrainProxy>(&plains_, false);
        }
    }
}

void TerrainMap::setLogger(std::shared_ptr<ILogger> logger) {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (grid_[y][x]) grid_[y][x]->setLogger(logger);
            if (neutrals_[y][x]) neutrals_[y][x]->setLogger(logger);
        }
    }
}

bool TerrainMap::inBounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

void TerrainMap::setTerrain(int x, int y, const Terrain* terrainType, bool enableLog) {
    if (inBounds(x, y) && terrainType) {
        grid_[y][x] = std::make_unique<TerrainProxy>(terrainType, enableLog);
    }
}

const TerrainProxy* TerrainMap::getTerrainAt(int x, int y) const {
    return inBounds(x, y) ? grid_[y][x].get() : nullptr;
}

void TerrainMap::setNeutralObject(int x, int y, std::unique_ptr<NeutralObject> obj) {
    if (inBounds(x, y)) {
        neutrals_[y][x] = std::move(obj);
    }
}

NeutralObject* TerrainMap::getNeutralObjectAt(int x, int y) const {
    return inBounds(x, y) ? neutrals_[y][x].get() : nullptr;
}
