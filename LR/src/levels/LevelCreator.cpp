#include "LevelCreator.h"
#include "LevelData.h"
#include "Robot.h"
#include <memory>

std::unique_ptr<Game> LevelCreator::createLevel(const LevelData& level, const DifficultySettings& settings) const{
    auto game = std::make_unique<Game>(level.width, level.height);
    game->setDifficulty(settings);
    int rankBonus = settings.enemyRankBonus();
    for (Coordinates pos : level.walls){
        game->addWall(pos);
    }
    for (const FactoryData& factory : level.factories){
        game->addFactory(factory.position, factory.spawnInterval, factory.enemyRank + rankBonus);
    }
    for (const RobotData& data : level.robots){
        auto robot = std::make_unique<Robot>(data.health, data.health, data.attack, data.energy, data.energy,
             data.expToUpRank, data.side, data.visionRadius);
        int rank = data.rank;
        if (data.side == Side::enemy){
            rank += rankBonus;
        }
        robot->upRankTo(rank);
        robot->addHealth(robot->getMaxHealth() - robot->getHealth());
        robot->addEnergy(robot->getMaxEnergy() - robot->getEnergy());
        game->addRobot(data.position, std::move(robot));
    }
    game->generateCellStatuses(level.statusesCnt);
    return game;
}