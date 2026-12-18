#pragma once
#include "SaveData.h"
#include "Randomizer.h"
#include "StatusOnCell.h"
#include "AbilitySystem.h"
#include <memory>

class Game;
class Robot;

class SaveSystem{
    Randomizer randomizer;
    StatusOnCell statusOnCell;
    AbilitySystem abilitySystem;
    SaveRobot collectRobotData(const Robot& robot, Coordinates pos, bool isPlayer) const;
    std::unique_ptr<Robot> restoreRobot(const SaveRobot& robotdata) const;
public:
    SaveSystem();
    SaveData collectData(const Game& game, GameMode mode, int levelNumber) const;
    std::unique_ptr<Game> restore(const SaveData& data) const;
};