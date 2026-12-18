#include "OverloadStatus.h"
#include <stdexcept>

StatusType OverloadStatus::getType() const{
    return StatusType::overload;
}

int OverloadStatus::getValue() const{
    return 1;
}

void OverloadStatus::mergeWith(const Status& other){
    if (other.getType() != StatusType::overload){
        throw std::invalid_argument("Перегрузку нельзя объединить с другим статусом");
    }
}

bool OverloadStatus::isFinished() const{
    return used;
}

int OverloadStatus::endOfTurn(){
    return 0;
}

int OverloadStatus::absorbDamage(int damage){
    return damage;
}

bool OverloadStatus::blocksMovement() const{
    return false;
}

bool OverloadStatus::blocksAbilities() const{
    return !used;
}

void OverloadStatus::attemptUseAbility(){
    used = true;
}