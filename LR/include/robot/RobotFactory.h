#pragma once
#include "Coordinates.h"
#include <memory>
#include <vector>

class Robot;

class RobotFactory{
    Coordinates pos;
    int spawnInterval;
    int turnsLeft;
    int enemyRank;
    static constexpr int ENEMY_HEALTH = 30;
    static constexpr int ENEMY_ATTACK = 10;
    static constexpr int ENEMY_ENERGY = 50;
    static constexpr int ENEMY_EXP_TO_RANK_UP = 10;
public:
    static constexpr int SIZE = 2;
    RobotFactory(Coordinates pos, int spawnInterval, int enemyRank = 1, int turnsLeft = -1);
    std::vector<Coordinates> occupiedCells() const;
    std::vector<Coordinates> neighborCells() const;
    bool tick();
    std::unique_ptr<Robot> createEnemy() const;

    Coordinates getPos() const;
    int getInterval() const;
    int getEnemyRank() const;
    int getTurnsLeft() const;
};