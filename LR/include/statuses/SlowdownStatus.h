#pragma once
#include "Status.h"

class SlowdownStatus final : public Status{
    int turnsLeft;
public:
    SlowdownStatus(int turns = 1);
    StatusType getType() const override;
    int getValue() const override;
    void mergeWith(const Status& other) override;
    bool isFinished() const override;
    int endOfTurn() override;
    int absorbDamage(int damage) override;
    bool blocksMovement() const override;
    bool blocksAbilities() const override;
    void attemptUseAbility() override;
};