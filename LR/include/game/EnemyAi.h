#pragma once
#include "Direction.h"
#include <array>
#include "Randomizer.h"

class Field;
class Robot;
class AbilitySystem;

class EnemyAi{
    Randomizer& randomizer;
    static constexpr std::array<Direction, 4> DIRECTIONS = {
        Direction::up, Direction::right, Direction::down, Direction::left
    };
    static constexpr int TELEPORT_CHANCE = 20;
    static constexpr int TELEPORT_RADIUS = 5;
public:
    EnemyAi(Randomizer& randomizer);
    Direction chooseDirection();
    void useAbilities(Field& field, Robot& robot, AbilitySystem& abilitySystem);
};