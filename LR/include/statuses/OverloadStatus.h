#pragma once
#include "Status.h"

class OverloadStatus final : public Status{
    bool used = false;
public:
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