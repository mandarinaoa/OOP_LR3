#include "Game.h"
#include <algorithm>
#include <stdexcept>
#include <iostream>

Game::Game(int width, int height)
    :field(width, height),
    randomizer(),
    statusOnCell(randomizer),
    abilitySystem(statusOnCell),
    movementSystem(statusOnCell), 
    enemyAi(randomizer),
    fogOfWar(width, height) {}

Robot* Game::placeRobot(Coordinates pos, std::unique_ptr<Robot> robot){
    if (robot == nullptr){
        throw std::invalid_argument("Робот не должен быть пустым");
    }
    Robot* rawRobot = robot.get();
    if (!field.putRobot(pos, rawRobot)){
        throw std::invalid_argument("Нельзя поставить робота в эту клетку");
    }
    robots.push_back(std::move(robot));
    if(rawRobot->getSide() == Side::enemy && rawRobot->getCountAbility() == 0){
        giveEnemyAbility(*rawRobot);
    }
    return rawRobot;
}

void Game::addWall(Coordinates pos){
    field.changeCellType(pos, CellType::impassable);
}

void Game::addPlayer(Coordinates pos, std::unique_ptr<Robot> robot){
    if (robot == nullptr){
        throw std::invalid_argument("Робот не должен быть пустым");
    }
    if (player != nullptr){
        throw std::logic_error("Игрок уже добавлен");
    }
    if (robot->getSide() != Side::friendly){
        throw std::invalid_argument("Игрок должен быть дружественной стороны");
    }
    player = placeRobot(pos, std::move(robot));
    updateFog();
}

void Game::addRobot(Coordinates pos, std::unique_ptr<Robot> robot){
    placeRobot(pos, std::move(robot));
}

void Game::makeComputerTurn(){
    for (auto& robot : robots){
        if (!player->isAlive()){
            return;
        }
        if (robot.get() == player || !robot->isAlive()){
            continue;
        }
        enemyAi.useAbilities(field, *robot, abilitySystem);
        movementSystem.move(field, robot.get(), enemyAi.chooseDirection());
    }
}

void Game::removeDeadRobots(){
    for (auto& robot : robots){
        if (!robot->isAlive()){
            std::optional<Coordinates> pos = field.posRobot(robot.get());
            if (pos.has_value()){
                field.removeRobot(pos.value());
            }
        }
    }
    robots.erase(
        std::remove_if(robots.begin(), robots.end(),
            [this](const std::unique_ptr<Robot>& robot){
                return !robot->isAlive() && robot.get() != player;
            }),
        robots.end());
}

void Game::restoreAllEnergy(){
    for (auto& robot : robots){
        if (robot->isAlive()){
            robot->restoreEnergy();
        }
    }
}

void Game::updateStatus(){
    if (!player->isAlive()){
        status = GameStatus::defeat;
        return;
    }
    bool enemyAlive = std::any_of(robots.begin(), robots.end(),
        [](const std::unique_ptr<Robot>& robot){
            return robot->getSide() == Side::enemy && robot->isAlive();
        });
    if (!enemyAlive){
        status = GameStatus::victory;
    }
}

void Game::finishTurn(){
    makeComputerTurn();
    if (difficulty.hasModifier(Modifier::randomStatusEachTurn) && player->isAlive()){
        statusOnCell.giveRandomStatus(*player);
    }
    processStatuses();
    removeDeadRobots();
    spawnFromFactories();
    restoreAllEnergy();
    abilityUsed = false;
    updateStatus();
    updateFog();
}

ActionResult Game::playerMove(Direction dir){
    checkPlayerCanAct();
    ActionResult result = movementSystem.move(field, player, dir);
    if (result == ActionResult::moved || result == ActionResult::interactionCompleted){
        finishTurn();
    }
    return result;
}

void Game::skipTurn(){
    checkPlayerCanAct();
    finishTurn();
}

const Field& Game::getField() const{
    return field;
}

const Robot* Game::getPlayer() const{
    return player;
}

GameStatus Game::getStatus() const{
    return status;
}

void Game::addFactory(Coordinates pos, int spwanInterval, int enemyRank, int turnsLeft){
    factorySystem.addFactory(field, pos, spwanInterval, enemyRank, turnsLeft);
}

void Game::spawnFromFactories(){
    for (auto& spawned : factorySystem.spawnEnemies(field)){
        placeRobot(spawned.first, std::move(spawned.second));
    }
}

void Game::updateFog(){
    std::optional<Coordinates> pos = field.posRobot(player);
    if (pos.has_value()){
        fogOfWar.update(field, pos.value(), player->getVisionRadius());
    }
}

const FogOfWar& Game::getFogOfWar() const{
    return fogOfWar;
}

void Game::processStatuses(){
    for (auto& robot : robots){
        if (robot->isAlive()){
            robot->endTurn();
        }
    }
}

void Game::generateCellStatuses(int statusesCnt){
    statusOnCell.placeStatuses(field, statusesCnt);
}

void Game::checkPlayerCanAct() const{
    if (player == nullptr){
        throw std::logic_error("Игрок не добавлен");
    }
    if(status != GameStatus::playing){
        throw std::logic_error("Игра уже закончена");
    }
}

void Game::giveEnemyAbility(Robot& robot){
    AbilityType type = AbilityType::heal;
    if (randomizer.randInt(0, 1) == 1){
        type = AbilityType::teleport;
    }
    robot.addAbility(abilitySystem.createAbility(type));
}

void Game::chooseStartAbility(AbilityType type){
    checkPlayerCanAct();
    if (player->getCountAbility() > 0){
        throw std::logic_error("Начальная способность уже выбрана");
    }
    player->addAbility(abilitySystem.createAbility(type));
}

bool Game::playerUseAbility(int abilityIndex, Coordinates target){
    checkPlayerCanAct();
    if (abilityLimitReach()){
        return false;
    }
    bool used = abilitySystem.useAbility(field, *player, abilityIndex, target);
    if (used){
        abilityUsed = true;
    }
    removeDeadRobots();
    updateStatus();
    updateFog();
    return used;
}

void Game::addNewAbility(AbilityType type){
    checkPlayerCanAct();
    if(player->getUpgradePoints() <= 0){
        throw std::logic_error("Нет доступных улучшений");
    }
    player->addAbility(abilitySystem.createAbility(type));
    player->spendUpgradePoint();
}

bool Game::upgradePlayerAbility(int abilityIndex){
    checkPlayerCanAct();
    if (difficulty.hasModifier(Modifier::noUpgrades)){
        throw std::logic_error("Улучшение способностей запрещено");
    }
    if (player->getUpgradePoints() <= 0){
        throw std::logic_error("Нет доступных улучшений");
    }
    if (!player->upgradeAbility(abilityIndex)){
        return false;
    }
    player->spendUpgradePoint();
    return true;
}

bool Game::canUpgradePlayer() const{
    if (player == nullptr || player->getUpgradePoints() <= 0){
        return false;
    }
    if (difficulty.hasModifier(Modifier::noUpgrades)){
        return false;
    }
    if (player->getCountAbility() < static_cast<int>(AbilitySystem::ALL_ABILITY_TYPES.size())){
        return true;
    }
    for (int index = 0; index < player->getCountAbility(); index++){
        if (player->getAbility(index).canUpgrade()){
            return true;
        }
    }
    return false;
}


void Game::transferPlayer(Game& nextGame, Coordinates pos){
    if (player == nullptr || status != GameStatus::victory){
        throw std::logic_error("Нельзя перенести игрока");
    }
    if (&nextGame == this || nextGame.player != nullptr){
        throw std::logic_error("Неверный уровень для переноса игрока");
    }
    if (!nextGame.field.posInField(pos) || !nextGame.field.posIsPassable(pos) || nextGame.field.whoInCell(pos) != nullptr){
        throw std::invalid_argument("Неверная позиция игрока");
    }
    auto robotIsPlayer = robots.begin();
    for (; robotIsPlayer != robots.end(); ++robotIsPlayer){
        if (robotIsPlayer->get() == player){
            break;
        }
    }
    if (robotIsPlayer == robots.end()){
        throw std::logic_error("Игрок не найден");
    }
    nextGame.robots.reserve(nextGame.robots.size() + 1);
    std::optional<Coordinates> posPlayer = field.posRobot(player);
    if (!posPlayer.has_value()){
        throw std::logic_error("Игрока нет на поле");
    }
    field.removeRobot(posPlayer.value());
    player->resetForNextLevel(difficulty.hasModifier(Modifier::keepStatuses));
    nextGame.addPlayer(pos, std::move(*robotIsPlayer));
    robots.erase(robotIsPlayer);
    player = nullptr;
}


const std::vector<std::unique_ptr<Robot>>& Game::getRobots() const{
    return robots;
}

const std::vector<RobotFactory>& Game::getFactories() const{
    return factorySystem.getFactories();
}

void Game::addCellStatus(Coordinates pos, StatusType type){
    field.addCellStatus(pos, type);
}

void Game::noteOpenCells(Coordinates pos){
    if (field.getCellType(pos) == CellType::passable){
        throw std::invalid_argument("Нельзя запоминать проходимую клетку");
    }

    fogOfWar.noteOpenCells(pos);
}


const DifficultySettings& Game::getDifficulty() const{
    return difficulty;
}

void Game::setDifficulty(const DifficultySettings& setting){
    difficulty = setting;
}

bool Game::isAbilityUsed() const{
    return abilityUsed;
}

void Game::restoreAbilityUsed(bool used){
    abilityUsed = used;
}

bool Game::abilityLimitReach() const{
    return difficulty.hasModifier(Modifier::oneAbilityInTurn) && abilityUsed;
}


