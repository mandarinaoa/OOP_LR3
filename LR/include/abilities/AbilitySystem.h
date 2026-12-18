#pragma once
#include "AbilityType.h"
#include "Coordinates.h"
#include <array>
#include <memory>

class Ability;
class Field;
class Robot;
class StatusOnCell;

class AbilitySystem{
    StatusOnCell& statusOnCell;
public:
    static constexpr std::array<AbilityType, 4> ALL_ABILITY_TYPES = {
        AbilityType::aroundStrike, AbilityType::farStrike, AbilityType::heal, AbilityType::teleport
    };
    AbilitySystem(StatusOnCell& statusOnCell);
    bool useAbility(Field& field, Robot& user, int abilityIndex, Coordinates targetCell);
    std::unique_ptr<Ability> createAbility(AbilityType type) const;
};