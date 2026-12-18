#include "SaveSystem.h"
#include "Game.h"
#include "Robot.h"
#include <stdexcept>
#include <set>
#include <utility>

SaveSystem::SaveSystem():statusOnCell(randomizer), abilitySystem(statusOnCell){}

SaveRobot SaveSystem::collectRobotData(const Robot& robot, Coordinates pos, bool isPlayer) const{
    SaveRobot robotdata{isPlayer, robot.getSide(), pos, robot.getHealth(), 
        robot.getMaxHealth(), robot.getAttack(), robot.getEnergy(),
        robot.getMaxEnergy(), robot.getExp(), robot.getExpToUpRank(),
        robot.getRank(), robot.getVisionRadius(), robot.getUpgradePoints(),
        {}, {}};
    for (int i = 0; i < robot.getCountAbility(); i++){
        robotdata.abilities.push_back(SaveAbility{robot.getAbility(i).getType(), robot.getAbility(i).getLevel()});
    }
    for (StatusType type : StatusOnCell::STATUS_TYPES){
        if (robot.hasStatus(type)){
            robotdata.statuses.push_back(SaveStatus{type, robot.getStatusValue(type)});
        }
    }
    return robotdata;
}


SaveData SaveSystem::collectData(const Game& game, GameMode mode, int levelNumber) const{
    const Field& field = game.getField();
    SaveData data{mode, levelNumber, field.getWidth(), field.getHeight(), {}, {}, {}, {}, {}, {}};
    for (int y = 0; y < field.getHeight(); y++){
        for (int x = 0; x < field.getWidth(); x++){
            Coordinates pos(x, y);
            if (field.getCellType(pos) == CellType::impassable){
                data.walls.push_back(pos);
            }
            for (StatusType type : field.getCellStatuses(pos)){
                data.cellStatuses.push_back(SaveCellStatus{pos, type});
            }
            if (game.getFogOfWar().isDiscovered(pos)){
                data.openCells.push_back(pos);
            }
        }
    }
    for (const RobotFactory& factory : game.getFactories()){
        data.factories.push_back(SaveFactory{factory.getPos(), factory.getInterval(), 
        factory.getEnemyRank(), factory.getTurnsLeft()});
    }
    for (const auto& robot : game.getRobots()){
        if (!robot->isAlive()){
            continue;
        }
        std::optional<Coordinates> pos = field.posRobot(robot.get());
        if (!pos.has_value()){
            throw std::logic_error("Робот отсутствует на поле");
        }
        data.robots.push_back(collectRobotData(*robot, pos.value(), robot.get() == game.getPlayer()));
    }
    data.difficulty = game.getDifficulty();
    data.abilityUsed = game.isAbilityUsed();
    return data;
}

std::unique_ptr<Robot> SaveSystem::restoreRobot(const SaveRobot& robotdata) const{
    if (robotdata.health <= 0){
        throw std::invalid_argument("Некорректное здоровье робота");
    }
   
    std::unique_ptr<Robot> robot = std::make_unique<Robot>(
        robotdata.health, robotdata.maxHealth,
        robotdata.attack, robotdata.energy, robotdata.maxEnergy,
        robotdata.expToUpRank, robotdata.side, robotdata.visionRadius);
    robot->restoreProgress(robotdata.exp, robotdata.rank, robotdata.upgradePoints);
    for (const SaveAbility& saveAbility : robotdata.abilities){
        std::unique_ptr<Ability> ability = abilitySystem.createAbility(saveAbility.type);
        for (int i = 0; i < saveAbility.level; i++){
            if (!ability->upgrade()){
                throw std::invalid_argument("Некорректный уровень способности");
            }
        }
        robot->addAbility(std::move(ability));
    }
    for (const SaveStatus& saveStatus : robotdata.statuses){
        if (robot->hasStatus(saveStatus.type)){
            throw std::invalid_argument("Повторяющийся статус");
        }
        robot->addStatus(statusOnCell.createStatus(saveStatus.type, saveStatus.value));
    }
    return robot;
}

std::unique_ptr<Game> SaveSystem::restore(const SaveData& data) const{
    std::unique_ptr<Game> game = std::make_unique<Game>(data.width, data.height);
    game->setDifficulty(data.difficulty);
    game->restoreAbilityUsed(data.abilityUsed);
    for (const Coordinates& pos : data.walls){
        if (game->getField().getCellType(pos) == CellType::impassable){
            throw std::invalid_argument("Повторяющаяся стена");
        }
        game->addWall(pos);
    }
    for (const SaveFactory& factory : data.factories){
        game->addFactory(factory.pos, factory.spawnInterval, 
            factory.enemyRank, factory.turnsLeft);
    }
    for (const SaveCellStatus& cellStatus : data.cellStatuses){
    game->addCellStatus(cellStatus.pos, cellStatus.type);
    }
    for (const SaveRobot& robot : data.robots){
        if (robot.isPlayer){
            game->addPlayer(robot.pos, restoreRobot(robot));
        }else{
            game->addRobot(robot.pos, restoreRobot(robot));
        }
    }
    if (game->getPlayer() == nullptr){
        throw std::invalid_argument("В сохранении отсутствует игрок");
    }
    for (const Coordinates& pos : data.openCells){
        game->noteOpenCells(pos);
    }
    return game;
}