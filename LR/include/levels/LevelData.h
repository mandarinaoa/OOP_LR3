#pragma once

#include "Side.h"
#include "Coordinates.h"
#include <vector>

struct RobotData{
    Coordinates position;
    int health;
    int attack;
    int energy;
    int expToUpRank;
    Side side;
    int visionRadius;
    int rank = 1;
};

struct FactoryData {
    Coordinates position;
    int spawnInterval;
    int enemyRank = 1;
};

struct LevelData{
    int width;
    int height;
    Coordinates playerStart;
    std::vector<Coordinates> walls;
    std::vector<FactoryData> factories;
    std::vector<RobotData> robots;
    int statusesCnt = 0;
};