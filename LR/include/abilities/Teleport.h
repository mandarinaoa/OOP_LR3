#pragma once
#include "Ability.h"

class Teleport final : public Ability{
    int level = 0;
    static constexpr int START_ENERGY_SPEND = 20;
    static constexpr int ENERGY_STEP = 5;
    static constexpr int RADIUS = 5;
    static constexpr int MAX_LEVEL = 3;
public:
    AbilityType getType() const override;
    int getLevel() const override;
    int getSpendEnergy() const override;
    bool needsTarget() const override;
    bool movesRobot() const override;
    bool canUpgrade() const override;
    bool upgrade() override;
    bool use(Field& field, Robot& user, Coordinates userPos, Coordinates targetPos) const override;
};