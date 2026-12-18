#include "Robot.h"
#include <stdexcept>
#include <utility>


Robot::Robot(int health, int maxHealth, int attack, int energy, int maxEnergy, int expToUpRank, Side side, int visionRadius)
    :health(health),
    maxHealth(maxHealth),
    attack(attack), 
    energy(energy), 
    maxEnergy(maxEnergy), 
    expToUpRank(expToUpRank), 
    side(side),
    visionRadius(visionRadius)
    {
        if (maxHealth <= 0 || maxEnergy <= 0 || health > maxHealth || health < 0 || attack < 0 || energy > maxEnergy || energy < 0 || expToUpRank <= 0 || visionRadius < 0){
            throw std::invalid_argument("Характеристики должны быть неотрицательны и не больше максимума, а максимальные значения - положительными");
        }
    }

int Robot::addValueWithLimit(int maxLimit, int curValue, int deltaValue){
    int resValue = curValue + deltaValue;
    if (resValue < 0){
        return 0;
    }else if (resValue > maxLimit){
        return maxLimit;
    }
    return resValue;
}

void Robot::rankUp(){
    while (experience >= expToUpRank){
        rank += 1;
        upgradePoints += 1;
        experience -= expToUpRank;
        maxHealth += INCREASE_MAX;
        maxEnergy += INCREASE_MAX;
        attack += INCREASE_ATTACK;
    }
}

void Robot::addHealth(int amount){
    if (amount < 0){
        throw std::invalid_argument("Добавление здоровья должно быть неотрицательным");
    }
    health = addValueWithLimit(maxHealth, health, amount);
}

void Robot::takeDamage(int amount){
    if (amount < 0){
        throw std::invalid_argument("Урон должен быть неотрицательным");
    }
    amount = statusSet.absorbDamage(amount);
    health = addValueWithLimit(maxHealth, health, -amount);
}

void Robot::addEnergy(int amount){
    if (amount < 0){
        throw std::invalid_argument("Добавление энергии должно быть неотрицательным");
    }
    energy = addValueWithLimit(maxEnergy, energy, amount);
}

bool Robot::spendEnergy(int amount){
    if (amount < 0){
        throw std::invalid_argument("Трата энергии должна быть неотрицательна");
    }
    if (energy < amount){
        return false;
    }else{
        energy = addValueWithLimit(maxEnergy, energy, -amount);
        return true;
    }
}

void Robot::addExp(int amount){
    if (amount < 0){
        throw std::invalid_argument("Опыт должен быть неотрицательным");
    }
    experience += amount;
    rankUp();
}

bool Robot::interaction(Robot& other){
    if (other.side != side){
        if (isAlive() && other.isAlive() && spendEnergy(LOSE_ENERGY)){
            dealDamage(other, attack);
            return true;
        }else{
            return false;
        }
    }else{
        if (isAlive() && other.isAlive()){
            other.addHealth(ADD_HEALTH);
            return true;
        }
        else{
            return false;
        }
    }
}

int Robot::getHealth() const{
    return health;
}

int Robot::getAttack() const{
    return attack;
}

int Robot::getEnergy() const{
    return energy;
}

int Robot::getExp() const{
    return experience;
}

int Robot::getRank() const{
    return rank;
}

Side Robot::getSide() const{
    return side;
}

bool Robot::isAlive() const{
    return health > 0;
}

void Robot::restoreEnergy(){
    addEnergy(ENERGY_PER_MOVE);
}

int Robot::getVisionRadius() const{
    return visionRadius;
}

int Robot::getMaxHealth() const{
    return maxHealth;
}

int Robot::getMaxEnergy() const{
    return maxEnergy;
}

int Robot::getExpToUpRank() const{
    return expToUpRank;
}

void Robot::addStatus(std::unique_ptr<Status> status){
    statusSet.add(std::move(status));
}

void Robot::endTurn(){
    int damage = statusSet.processTurnEnd();
    takeDamage(damage);
}

bool Robot::canMove() const{
    return isAlive() && !statusSet.blocksMovement();
}

bool Robot::registerAbilityAttempt(){
    return statusSet.registerAbilityAttempt();
}

bool Robot::hasStatus(StatusType type) const{
    return statusSet.hasStatus(type);
}

int Robot::getStatusValue(StatusType type) const{
    return statusSet.getValue(type);
}

void Robot::dealDamage(Robot& target, int damage){
    bool wasAlive = target.isAlive();
    target.takeDamage(damage);
    if (wasAlive && !target.isAlive()){
        addExp(PRIZE_FOR_KILL);
    }
}

bool Robot::hasAbility(AbilityType type) const{
    for (const auto& ability : abilities){
        if (ability->getType() == type){
            return true;
        }
    }
    return false;
}

void Robot::addAbility(std::unique_ptr<Ability> newAbility){
    if (newAbility == nullptr){
        throw std::invalid_argument("Способность не должна быть пустой");
    }
    if (hasAbility(newAbility->getType())){
            throw std::invalid_argument("У робота уже есть такая способность");
    }
    abilities.push_back(std::move(newAbility));
}


int Robot::getCountAbility() const{
    return static_cast<int>(abilities.size());
}

const Ability& Robot::getAbility(int index) const{
    if (index < 0 || index >= getCountAbility()){
        throw std::out_of_range("Неверный номер способности");
    }
    return *abilities[index];
}

bool Robot::upgradeAbility(int index){
    if (index < 0 || index >= getCountAbility()){
        return false;
    }
    return abilities[index]->upgrade();
}

int Robot::getUpgradePoints() const{
    return upgradePoints;
}

void Robot::spendUpgradePoint(){
    if (upgradePoints <= 0){
        throw std::logic_error("Нет доступных улучшений");
    }
    upgradePoints--;
}

void Robot::resetForNextLevel(bool keepStatuses){
    energy = maxEnergy;
    if (!keepStatuses){
        statusSet.clear();
    }
}


void Robot::upRankTo(int newRank){
    if (newRank < rank){
        throw std::invalid_argument("Новый ранг не может быть меньше текущего");
    }
    while (rank < newRank){
        addExp(expToUpRank - experience);
    }
}

void Robot::restoreProgress(int exp, int rank, int upgradePoints){
    if (exp < 0 || exp >= expToUpRank){
        throw std::invalid_argument("Некорректное значение опыта");
    }
    if (rank < 1){
        throw std::invalid_argument("Некорректный ранг");
    }
    if (upgradePoints < 0 || upgradePoints > rank - 1){
        throw std::invalid_argument("Некорректные очки улучшения");
    }
    this->experience = exp;
    this->rank = rank;
    this->upgradePoints = upgradePoints;
}

