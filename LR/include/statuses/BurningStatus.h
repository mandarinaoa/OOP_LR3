#pragma once
#include "Status.h"

class BurningStatus final : public Status{
    int turnsLeft;
    static constexpr int BURN_DAMAGE = 5;
public:
    BurningStatus(int turns);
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