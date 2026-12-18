#pragma once
#include "LevelData.h"
#include "Randomizer.h"
#include <optional>
#include <vector>


class GeneratorRandomLevel {
    typedef std::vector<std::vector<bool>> UsedCells;
    Randomizer randomizer;
    static constexpr int START_WIDTH = 10;
    static constexpr int START_HEIGHT = 6;
    static constexpr int MAX_WIDTH = 30;
    static constexpr int MAX_HEIGHT = 30;
    static constexpr int PLAYER_START_X = 1;
    static constexpr int PLAYER_START_Y = 1;
    static constexpr int WALL_PERCENT = 8;
    static constexpr int FIND_ATTEMPTS = 100;
    static constexpr int LEVELS_FOR_FACTORY = 3;
    static constexpr int MAX_FACTORIES = 3;
    static constexpr int START_SPAWN_INTERVAL = 12;
    static constexpr int MIN_SPAWN_INTERVAL = 5;
    static constexpr int START_ENEMIES = 2;
    static constexpr int MAX_ENEMIES = 10;
    static constexpr int LEVELS_FOR_ENEMY_RANK = 2;
    static constexpr int STATUSES_CNT_STEP = 4;
    static constexpr int MAX_STATUSES_CNT = 30;
    static constexpr int ENEMY_HEALTH = 30;
    static constexpr int ENEMY_ATTACK = 10;
    static constexpr int ENEMY_ENERGY = 50;
    static constexpr int ENEMY_EXP_TO_RANK_UP = 10;
    static constexpr int ENEMY_VISION_RADIUS = 3;
    static constexpr int SAFE_RADIUS = 2;
    int enemyRank(int levelNumber) const;
    void reserveRect(UsedCells& used, int left, int top, int right, int bottom) const;
    bool blockIsFree(const UsedCells& used, int left, int top) const;
    std::optional<Coordinates> findFreeCell(const UsedCells& used);
    std::optional<Coordinates> findFreeBlock(const UsedCells& used);
    void placeFactories(LevelData& level, UsedCells& used, int levelNumber);
    void placeWalls(LevelData& level, UsedCells& used);
    void placeEnemies(LevelData& level, UsedCells& used, int levelNumber);
public:
    LevelData generate(int levelNumber);
};
