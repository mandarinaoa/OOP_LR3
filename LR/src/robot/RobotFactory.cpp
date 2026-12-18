#include "RobotFactory.h"
#include "Robot.h"
#include <stdexcept>

RobotFactory::RobotFactory(Coordinates pos, int spawnInterval, int enemyRank, int turnsLeft)
    :pos(pos), spawnInterval(spawnInterval), turnsLeft(turnsLeft), enemyRank(enemyRank){
    if (spawnInterval <= 0){
        throw std::invalid_argument("Интервал создания роботов должен быть положительным");
    }
    if (enemyRank < 1){
        throw std::invalid_argument("Ранг врага должен быть положительным");
    }
    if (turnsLeft == -1){
        this->turnsLeft = spawnInterval;
    }
    if (this->turnsLeft < 1 || this->turnsLeft > spawnInterval){
        throw std::invalid_argument("Некорректный счетичик фабрики");
    }
}

std::vector<Coordinates> RobotFactory::occupiedCells() const{
    std::vector<Coordinates> cells;
    for (int dy = 0; dy < SIZE; dy++){
        for (int dx = 0; dx < SIZE; dx++){
            cells.push_back(Coordinates(pos.getX() + dx, pos.getY() + dy));
        }
    }
    return cells;
}

std::vector<Coordinates> RobotFactory::neighborCells() const{
    std::vector<Coordinates> cells;
    for (int dy = -1; dy <= SIZE; dy++){
        for (int dx = -1; dx <= SIZE; dx++){
            bool insideFactory = dx >= 0 && dx < SIZE && dy >= 0 && dy < SIZE;
            if (!insideFactory){
                cells.push_back(Coordinates(pos.getX()+dx, pos.getY()+dy));
            }
        }
    }
    return cells;
}

bool RobotFactory::tick(){
    turnsLeft--;
    if (turnsLeft > 0){
        return false;
    }
    turnsLeft = spawnInterval;
    return true;
}

std::unique_ptr<Robot> RobotFactory::createEnemy() const{
    auto robot = std::make_unique<Robot>(ENEMY_HEALTH, ENEMY_HEALTH, ENEMY_ATTACK,
        ENEMY_ENERGY, ENEMY_ENERGY, ENEMY_EXP_TO_RANK_UP, Side::enemy);
    robot->upRankTo(enemyRank);
    robot->addHealth(robot->getMaxHealth() - robot->getHealth());
    robot->addEnergy(robot->getMaxEnergy() - robot->getEnergy());
    return robot;
}

Coordinates RobotFactory::getPos() const{
    return pos;
}

int RobotFactory::getInterval() const{
    return spawnInterval;
}

int RobotFactory::getEnemyRank() const{
    return enemyRank;
}

int RobotFactory::getTurnsLeft() const{
    return turnsLeft;
}
