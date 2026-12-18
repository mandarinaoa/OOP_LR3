#include "AbilitySystem.h"
#include "Ability.h"
#include "StatusOnCell.h"
#include "Field.h"
#include "Robot.h"

#include "AroundStrike.h"
#include "FarStrike.h"
#include "Heal.h"
#include "Teleport.h"

#include <optional>
#include <stdexcept>

AbilitySystem::AbilitySystem(StatusOnCell& statusOnCell):statusOnCell(statusOnCell){}

bool AbilitySystem::useAbility(Field& field, Robot& user, int abilityIndex, Coordinates targetPos){
    if (!user.isAlive()){
        throw std::invalid_argument("Мёртвый робот не может использовать способность");
    }
    std::optional<Coordinates> userPos = field.posRobot(&user);
    if (!userPos.has_value()){
        throw std::invalid_argument("Робота нет на поле");
    }
    const Ability& ability = user.getAbility(abilityIndex);
    if (!user.registerAbilityAttempt()){
        return false;
    }
    if (ability.movesRobot() && !user.canMove()){
        return false;
    }
    if (user.getEnergy() < ability.getSpendEnergy()){
        return false;
    }
    if (!ability.use(field, user, userPos.value(), targetPos)){
        return false;
    }
    user.spendEnergy(ability.getSpendEnergy());
    if (ability.movesRobot()){
        statusOnCell.robotStepOnCell(field, user, targetPos);
    }
    return true;
}

std::unique_ptr<Ability> AbilitySystem::createAbility(AbilityType type) const{
    switch (type) {
        case AbilityType::aroundStrike:
            return std::make_unique<AroundStrike>();
        case AbilityType::farStrike:
            return std::make_unique<FarStrike>();
        case AbilityType::heal:
            return std::make_unique<Heal>();
        case AbilityType::teleport:
            return std::make_unique<Teleport>();
    }
    throw std::invalid_argument("Неизвестный тип способности");
}