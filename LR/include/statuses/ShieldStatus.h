#pragma once
#include "Status.h"

class ShieldStatus final : public Status{
    int amount;
public:
    ShieldStatus(int amount);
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