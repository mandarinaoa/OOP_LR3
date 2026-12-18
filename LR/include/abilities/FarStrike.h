#pragma once
#include "Ability.h"

class FarStrike final : public Ability{
    int level = 0;
    static constexpr int ENERGY_SPEND = 25;
    static constexpr int RADIUS = 3;
    static constexpr int START_DAMAGE = 25;
    static constexpr int DAMAGE_STEP = 10;
    static constexpr int BURNING_TURNS = 3;
    static constexpr int MAX_LEVEL = 3;
    int getDamage() const;
public:
    AbilityType getType() const override;
    int getLevel() const override;
    int getSpendEnergy() const override;
    bool needsTarget() const override;
    bool movesRobot() const override;
    bool canUpgrade() const override;
    bool upgrade() override;
    bool use(Field& field, Robot& user, Coordinates userPos, Coordinates target) const override;
};