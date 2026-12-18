#include "SlowdownStatus.h"
#include <stdexcept>

SlowdownStatus::SlowdownStatus(int turns):turnsLeft(turns){
    if (turns <= 0){
        throw std::invalid_argument("Длительность замедления должна быть положительной");
    }
}

StatusType SlowdownStatus::getType() const{
    return StatusType::slowdown;
}

int SlowdownStatus::getValue() const{
    return turnsLeft;
}

void SlowdownStatus::mergeWith(const Status& other){
    if (other.getType() != StatusType::slowdown){
        throw std::invalid_argument("Замедление нельзя объединить с другим статусом");
    }
    turnsLeft += other.getValue();
}

bool SlowdownStatus::isFinished() const{
    return turnsLeft <= 0;
}

int SlowdownStatus::endOfTurn(){
    turnsLeft--;
    return 0;
}

bool SlowdownStatus::blocksMovement() const{
    return turnsLeft > 0;
}

int SlowdownStatus::absorbDamage(int damage){
    return damage;
}

bool SlowdownStatus::blocksAbilities() const{
    return false;
}

void SlowdownStatus::attemptUseAbility(){}