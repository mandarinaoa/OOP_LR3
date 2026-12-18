#pragma once
#include "AbilityType.h"
#include "Coordinates.h"

class Field;
class Robot;

class Ability{
public:
    virtual AbilityType getType() const = 0;
    virtual int getLevel() const = 0;
    virtual int getSpendEnergy() const = 0;
    virtual bool needsTarget() const = 0;
    virtual bool movesRobot() const = 0;
    virtual bool canUpgrade() const = 0;
    virtual bool upgrade() = 0;
    virtual bool use(Field& field, Robot& user, Coordinates userPos, Coordinates targetPos) const = 0;
    virtual ~Ability() = 0;
};