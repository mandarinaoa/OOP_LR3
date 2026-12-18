#include "Heal.h"
#include "Robot.h"
#include "ShieldStatus.h"
#include <memory>
#include <stdexcept>

int Heal::getHealAmount() const{
    return START_HEAL + HEAL_STEP*level;
}

AbilityType Heal::getType() const{
    return AbilityType::heal;
}

int Heal::getLevel() const{
    return level;
}

int Heal::getSpendEnergy() const{
    return ENERGY_SPEND;
}

bool Heal::needsTarget() const{
    return false;
}

bool Heal::movesRobot() const{
    return false;
}

bool Heal::canUpgrade() const{
    return level < MAX_LEVEL;
}

bool Heal::upgrade(){
    if (!canUpgrade()){
        return false;
    }
    level++;
    return true;
}

bool Heal::use(Field&, Robot& user, Coordinates, Coordinates) const{
    int healAmount = getHealAmount();
    int lostHealth = user.getMaxHealth() - user.getHealth();
    user.addHealth(healAmount);
    if (healAmount > lostHealth){
        user.addStatus(std::make_unique<ShieldStatus>(healAmount - lostHealth));
    }
    return true;
}