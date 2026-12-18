#pragma once
#include "Field.h"
#include "Robot.h"
#include "MovementSystem.h"
#include "EnemyAi.h"
#include "GameStatus.h"
#include "Direction.h"
#include "ActionResult.h"
#include "Coordinates.h"
#include "FactorySystem.h"
#include "FogOfWar.h"
#include "Randomizer.h"
#include "StatusOnCell.h"
#include "AbilitySystem.h"
#include "AbilityType.h"
#include "DifficultySettings.h"
#include <memory>
#include <vector>
#include <optional>


class Game{
    Field field;
    Randomizer randomizer;
    StatusOnCell statusOnCell;
    AbilitySystem abilitySystem;
    MovementSystem movementSystem;
    EnemyAi enemyAi;
    std::vector<std::unique_ptr<Robot>> robots;
    Robot* player = nullptr;
    GameStatus status = GameStatus::playing;
    Robot* placeRobot(Coordinates pos, std::unique_ptr<Robot> robot);
    FactorySystem factorySystem;
    FogOfWar fogOfWar;
    void makeComputerTurn();
    void removeDeadRobots();
    void restoreAllEnergy();
    void updateStatus();
    void finishTurn();
    void spawnFromFactories();
    void updateFog();
    void processStatuses();
    void checkPlayerCanAct() const;
    void giveEnemyAbility(Robot& robot);
    DifficultySettings difficulty;
    bool abilityUsed = false;
public:
    Game(int width, int height);
    void addWall(Coordinates pos);
    void addPlayer(Coordinates pos, std::unique_ptr<Robot> robot);
    void addRobot(Coordinates pos, std::unique_ptr<Robot> robot);
    ActionResult playerMove(Direction dir);
    void skipTurn();
    const Field& getField() const;
    const Robot* getPlayer() const;
    GameStatus getStatus() const;
    void addFactory(Coordinates pos, int spawnInterval, int enemyRank = 1, int turnsLeft = -1);
    const FogOfWar& getFogOfWar() const;
    Game(const Game&) = delete;
    Game(Game&&) = delete;
    void generateCellStatuses(int statuseCnt = 0);

    void chooseStartAbility(AbilityType type);
    bool playerUseAbility(int abilityIndex, Coordinates target);
    void addNewAbility(AbilityType type);
    bool upgradePlayerAbility(int abilityIndex);
    bool canUpgradePlayer() const;

    void transferPlayer(Game& nextGame, Coordinates pos);

    const std::vector<std::unique_ptr<Robot>>& getRobots() const;
    const std::vector<RobotFactory>& getFactories() const;
    void addCellStatus(Coordinates pos, StatusType type);
    void noteOpenCells(Coordinates pos);

    const DifficultySettings& getDifficulty() const;

    void setDifficulty(const DifficultySettings& settings);
    bool isAbilityUsed() const;
    void restoreAbilityUsed(bool used);
    bool abilityLimitReach() const;
};