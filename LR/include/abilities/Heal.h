#pragma once
#include "Ability.h"


class Heal final : public Ability{
    int level = 0;
    static constexpr int ENERGY_SPEND = 15;
    static constexpr int START_HEAL = 30;
    static constexpr int HEAL_STEP = 10;
    static constexpr int MAX_LEVEL = 3;
    int getHealAmount() const;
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