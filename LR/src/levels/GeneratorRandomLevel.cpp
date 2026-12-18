#include "GeneratorRandomLevel.h"
#include "RobotFactory.h"
#include <algorithm>

int GeneratorRandomLevel::enemyRank(int levelNumber) const{
    return 1 + (levelNumber - 1)/LEVELS_FOR_ENEMY_RANK;
}

void GeneratorRandomLevel::reserveRect(UsedCells& used, int left, int top, int right, int bottom) const{
    int height = static_cast<int>(used.size());
    int width = static_cast<int>(used[0].size());
    for (int y = top; y <= bottom; y++){
        for (int x = left; x <= right; x++){
            if (x >= 0 && x < width && y >= 0 && y < height){
                used[y][x] = true;
            }
        }
    }
}

bool GeneratorRandomLevel::blockIsFree(const UsedCells& used, int left, int top) const{
    int height = static_cast<int>(used.size());
    int width = static_cast<int>(used[0].size());
    if (left + RobotFactory::SIZE > width || top + RobotFactory::SIZE > height){
        return false;
    }
    for (int y = top; y < top + RobotFactory::SIZE; y++){
        for (int x = left; x < left + RobotFactory::SIZE; x++){
            if (used[y][x]){
                return false;
            }
        }
    }
    return true;
}

std::optional<Coordinates> GeneratorRandomLevel::findFreeCell(const UsedCells& used){
    int height = static_cast<int>(used.size());
    int width = static_cast<int>(used[0].size());
    int start = randomizer.randInt(0, height * width - 1);

    for (int i = 0; i < height*width; i++){
        int index = (start + i) % (height*width);
        int x = index % width;
        int y = index / width;

        if (!used[y][x]){
            return Coordinates(x, y);
        }
    }
    return std::nullopt;
}

std::optional<Coordinates> GeneratorRandomLevel::findFreeBlock(const UsedCells& used){
    int height = static_cast<int>(used.size());
    int width = static_cast<int>(used[0].size());
    int start = randomizer.randInt(0, height * width - RobotFactory::SIZE);

    for (int i = 0; i < height*width; i++){
        int index = (start + i) % (height*width);
        int x = index % width;
        int y = index / width;

        if (blockIsFree(used, x, y)){
            return Coordinates(x, y);
        }
    }
    return std::nullopt;
}

void GeneratorRandomLevel::placeFactories(LevelData& level, UsedCells& used, int levelNumber){
    int count = std::min(MAX_FACTORIES, levelNumber / LEVELS_FOR_FACTORY);
    int interval = std::max(MIN_SPAWN_INTERVAL, START_SPAWN_INTERVAL - levelNumber);
    for (int i = 0; i < count; i++){
        auto place = findFreeBlock(used);
        if (!place.has_value()){
            break;
        }
        int left = place->getX();
        int top = place->getY();
        reserveRect(used, left-1, top-1, left + RobotFactory::SIZE, top + RobotFactory::SIZE);
        level.factories.push_back(FactoryData{*place, interval, enemyRank(levelNumber)});
    }
}

void GeneratorRandomLevel::placeWalls(LevelData& level, UsedCells& used){
    int count = level.width * level.height * WALL_PERCENT / 100;
    for (int i = 0; i < count; i++){
        auto cell = findFreeCell(used);
        if (!cell){
            break;
        }
        used[cell->getY()][cell->getX()] = true;
        level.walls.push_back(*cell);
    }
}

void GeneratorRandomLevel::placeEnemies(LevelData& level, UsedCells& used, int levelNumber){
    int count = std::min(MAX_ENEMIES, START_ENEMIES+levelNumber);
    for (int i = 0; i < count; i++){
        auto cell = findFreeCell(used);
        if (!cell){
            break;
        }
        used[cell->getY()][cell->getX()] = true;
        level.robots.push_back(RobotData{*cell, ENEMY_HEALTH, ENEMY_ATTACK, ENEMY_ENERGY, ENEMY_EXP_TO_RANK_UP, Side::enemy, ENEMY_VISION_RADIUS, enemyRank(levelNumber)});
    }
}

LevelData GeneratorRandomLevel::generate(int levelNumber){
    int width = std::min(MAX_WIDTH, START_WIDTH + levelNumber);
    int height = std::min(MAX_HEIGHT, START_HEIGHT + levelNumber);
    LevelData level {width, height, Coordinates(PLAYER_START_X, PLAYER_START_Y), {}, {}, {}};

    UsedCells usedCells(height, std::vector<bool>(width, false));
    reserveRect(usedCells, PLAYER_START_X - SAFE_RADIUS, PLAYER_START_Y - SAFE_RADIUS, PLAYER_START_X + SAFE_RADIUS, PLAYER_START_Y + SAFE_RADIUS);
    placeFactories(level, usedCells, levelNumber);
    placeWalls(level, usedCells);
    placeEnemies(level, usedCells, levelNumber);
    level.statusesCnt = std::min(MAX_STATUSES_CNT, STATUSES_CNT_STEP*(levelNumber-1));
    return level;
}