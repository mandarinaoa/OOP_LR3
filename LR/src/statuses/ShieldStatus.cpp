#include "ShieldStatus.h"
#include <stdexcept>
#include <algorithm>

ShieldStatus::ShieldStatus(int amount):amount(amount){
    if (amount <= 0){
        throw std::invalid_argument("Запас щита должен быть положительным");
    }
}

StatusType ShieldStatus::getType() const{
    return StatusType::shield;
}

int ShieldStatus::getValue() const{
    return amount;
}

void ShieldStatus::mergeWith(const Status& other){
    if (other.getType() != StatusType::shield){
        throw std::invalid_argument("Щит нельзя объединить с другим статусом");
    }
    amount += other.getValue();
}

bool ShieldStatus::isFinished() const{
    return amount <= 0;
}

int ShieldStatus::endOfTurn(){
    return 0;
}

int ShieldStatus::absorbDamage(int damage){
    if (damage < 0){
        throw std::invalid_argument("Урон должен быть неотрицательным");
    }
    int absorbed = std::min(damage, amount);
    amount -= absorbed;
    return damage - absorbed;
}

bool ShieldStatus::blocksMovement() const{
    return false;
}

bool ShieldStatus::blocksAbilities() const{
    return false;
}

void ShieldStatus::attemptUseAbility(){}