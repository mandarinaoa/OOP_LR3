#include "StatusSet.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

void StatusSet::add(std::unique_ptr<Status> status){
    if (status == nullptr){
        throw std::invalid_argument("Статус не должен быть пустым");
    }
    for (auto& cur : statuses){
        if (cur->getType() == status->getType()){
            cur->mergeWith(*status);
            return;
        }
    }
    statuses.push_back(std::move(status));
}

void StatusSet::removeFinished(){
    statuses.erase(
        std::remove_if(statuses.begin(), statuses.end(), 
        [](const std::unique_ptr<Status>& status){
            return status->isFinished();
        }), statuses.end());
}

int StatusSet::processTurnEnd(){
    int damageByStatuses = 0;
    for (auto& status : statuses){
        damageByStatuses += status ->endOfTurn();
    }
    removeFinished();
    return damageByStatuses;
}

int StatusSet::absorbDamage(int damage){
    for (auto& status : statuses){
        damage = status->absorbDamage(damage);
    }
    removeFinished();
    return damage;
}

bool StatusSet::blocksMovement() const{
    for (const auto& status : statuses){
        if (status->blocksMovement()){
            return true;
        }
    }
    return false;
}

bool StatusSet::registerAbilityAttempt(){
    for (auto& status : statuses){
        if (status->blocksAbilities()){
            status->attemptUseAbility();
            removeFinished();
            return false;
        }
    }
    return true;
}

bool StatusSet::hasStatus(StatusType type) const{
    for (const auto& status : statuses){
        if (status->getType() == type){
            return true;
        }
    }
    return false;
}

int StatusSet::getValue(StatusType type) const{
    for (const auto& status : statuses){
        if (status->getType() == type){
            return status->getValue();
        }
    }
    return 0;
}

void StatusSet::clear(){
    statuses.clear();
}