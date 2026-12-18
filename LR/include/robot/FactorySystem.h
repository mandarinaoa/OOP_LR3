#pragma once
#include "RobotFactory.h"
#include "Coordinates.h"
#include <memory>
#include <utility>
#include <vector>

class Field;
class Robot;

class FactorySystem{
    std::vector<RobotFactory> factories;
    bool cellIsFree(const Field& field, Coordinates pos) const;
public:
    void addFactory(Field& field, Coordinates pos, int spawnInterval, int enemyRank = 1, int turnsLeft = -1);
    std::vector<std::pair<Coordinates, std::unique_ptr<Robot>>> spawnEnemies(const Field& field);
    const std::vector<RobotFactory>& getFactories() const;
};