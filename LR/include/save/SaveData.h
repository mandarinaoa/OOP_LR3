#pragma once
#include "Coordinates.h"
#include "AbilityType.h"
#include "StatusType.h"
#include "Side.h"
#include "GameMode.h"
#include "DifficultySettings.h"
#include <vector>


struct SaveAbility{
    AbilityType type;
    int level;
};

struct SaveStatus{
    StatusType type;
    int value;
};

struct SaveCellStatus{
    Coordinates pos;
    StatusType type;
};

struct SaveRobot{
    bool isPlayer;
    Side side;
    Coordinates pos;
    int health;
    int maxHealth;
    int attack;
    int energy;
    int maxEnergy;
    int exp;
    int expToUpRank;
    int rank;
    int visionRadius;
    int upgradePoints;
    std::vector<SaveAbility> abilities;
    std::vector<SaveStatus> statuses;
};

struct SaveFactory{
    Coordinates pos;
    int spawnInterval;
    int enemyRank;
    int turnsLeft;
};

struct SaveData{
    GameMode mode;
    int levelNumber;
    int width;
    int height;
    std::vector<Coordinates> walls;
    std::vector<SaveFactory> factories;
    std::vector<SaveCellStatus> cellStatuses;
    std::vector<SaveRobot> robots;
    std::vector<Coordinates> openCells;
    DifficultySettings difficulty;
    bool abilityUsed = false;
};