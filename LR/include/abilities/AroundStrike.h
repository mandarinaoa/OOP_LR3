#pragma once
#include "Ability.h"

class AroundStrike final : public Ability {
    int level = 0;
    static constexpr int ENERGY_SPEND = 20;
    static constexpr int DAMAGE = 15;
    static constexpr int START_RADIUS = 1;
    static constexpr int MAX_LEVEL = 2;
    int getRadius() const;
public:
    AbilityType getType() const override;
    int getLevel() const override;
    int getSpendEnergy() const override;
    bool needsTarget() const override;
    bool movesRobot() const override;
    bool canUpgrade() const override;
    bool upgrade() override;
    bool use(Field& field, Robot& user, Coordinates userPos, Coordinates targePos) const override;
};