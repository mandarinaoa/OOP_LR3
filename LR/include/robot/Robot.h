#pragma once
#include "Side.h"
#include "StatusSet.h"
#include "Ability.h"
#include <memory>
#include <vector>


class Robot{
    int health;
    int maxHealth;
    int attack;
    int energy;
    int maxEnergy;
    int experience = 0;
    int expToUpRank;
    int rank = 1;
    Side side;
    int visionRadius;
    static constexpr int INCREASE_MAX = 20;
    static constexpr int INCREASE_ATTACK = 10;
    static constexpr int ADD_HEALTH = 15;
    static constexpr int PRIZE_FOR_KILL = 5;
    static constexpr int LOSE_ENERGY = 10;
    static constexpr int ENERGY_PER_MOVE = 5;
    static constexpr int DEFAULT_VISION_RADIUS = 3;
    int addValueWithLimit(int maxLimit, int curValue, int deltaValue);
    void rankUp();
    StatusSet statusSet;
    std::vector<std::unique_ptr<Ability>> abilities;
    int upgradePoints = 0;
public:
    Robot(int health, int maxHealth, int attack, int energy, int maxEnergy, int expToUpRank, Side side, int visionRadius = DEFAULT_VISION_RADIUS);
    void addHealth(int amount);
    void takeDamage(int amount);
    void addEnergy(int amount);
    bool spendEnergy(int amount);
    void addExp(int amount);
    bool interaction(Robot& other);
    int getHealth() const;
    int getAttack() const;
    int getEnergy() const;
    int getExp() const;
    int getRank() const;
    Side getSide() const;
    bool isAlive() const;
    void restoreEnergy();
    int getVisionRadius() const;
    int getMaxHealth() const;
    int getMaxEnergy() const;
    int getExpToUpRank() const;

    void addStatus(std::unique_ptr<Status> status);
    void endTurn();
    bool canMove() const;
    bool registerAbilityAttempt();
    bool hasStatus(StatusType type) const;
    int getStatusValue(StatusType type) const;

    void dealDamage(Robot& target, int damage);
    void addAbility(std::unique_ptr<Ability> ability);
    int getCountAbility() const;
    const Ability& getAbility(int index) const;
    bool upgradeAbility(int index);
    bool hasAbility(AbilityType type) const;
    int getUpgradePoints() const;
    void spendUpgradePoint();

    void resetForNextLevel(bool keepStatuses = false);
    void upRankTo(int newRank);

    void restoreProgress(int exp, int rank, int upgradePoints);
};