#include "BurningStatus.h"
#include <stdexcept>

BurningStatus::BurningStatus(int turns):turnsLeft(turns){
    if (turns <= 0){
        throw std::invalid_argument("Длительность горения должна быть положительной");
    }
}

StatusType BurningStatus::getType() const{
    return StatusType::burning;
}

int BurningStatus::getValue() const{
    return turnsLeft;
}

void BurningStatus::mergeWith(const Status& other){
    if (other.getType() != StatusType::burning){
        throw std::invalid_argument("Горение нельзя объединить с другим статусом");
    }
    turnsLeft += other.getValue();
}

bool BurningStatus::isFinished() const{
    return turnsLeft <= 0;
}

int BurningStatus::endOfTurn(){
    if (turnsLeft > 0){
        turnsLeft--;
        return BURN_DAMAGE;
    }
    return 0;
}

int BurningStatus::absorbDamage(int damage){
    return damage;
}

bool BurningStatus::blocksMovement() const{
    return false;
}

bool BurningStatus::blocksAbilities() const{
    return false;
}

void BurningStatus::attemptUseAbility(){}