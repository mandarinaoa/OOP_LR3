#include "FixLevels.h"
#include "LevelCreator.h"
#include "Robot.h"
#include <exception>
#include <memory>
#include <stdexcept>
#include <fstream>
#include <sstream>

FixLevels::FixLevels(const std::string& folder){
    loadLevels(folder);
}

void FixLevels::loadLevels(const std::string& folder){
    for (int number = 1; ; number++){
        std::string filename = folder + "/level" + std::to_string(number) + ".txt";
        std::ifstream file(filename);
        if (!file.is_open()){
            if (number == 1){
                throw std::runtime_error("Не найден файл level1.txt");
            }
            break;
        }
        LevelData level{0, 0, Coordinates(0, 0), {}, {}, {}};
        std::string line;
        int lineNumber = 0;
        bool hasSize = false;
        bool hasPlayer = false;
        while (std::getline(file, line)){
            lineNumber++;
            std::stringstream input(line);
            std::string command;
            if (!(input >> command)){
                continue;
            }
            if (command == "size"){
                input >> level.width >> level.height;
                hasSize = true;
            }
            else if (command == "player"){
                int x, y;
                input >> x >> y;
                level.playerStart = Coordinates(x, y);
                hasPlayer = true;
            }
            else if (command == "wall"){
                int x, y;
                input >> x >> y;
                level.walls.push_back(Coordinates(x, y));
            }
            else if (command == "factory"){
                int x, y, interval;
                input >> x >> y >> interval;
                FactoryData factory{Coordinates(x, y), interval};
                level.factories.push_back(factory);
            }
            else if (command == "enemy"){
                int x, y;
                int health, attack, energy, expToUpRank;
                input >> x >> y >> health >> attack >> energy >> expToUpRank;
                RobotData enemy {Coordinates(x, y), health, attack, energy, expToUpRank, Side::enemy, ENEMY_VISION_RADIUS};
                level.robots.push_back(enemy);
            }
            else{
                throw std::runtime_error("Неизвестная команда в файле " + filename);
            }
            if (input.fail()){
                throw std::runtime_error("Ошибка чтения строки " + std::to_string(lineNumber) + " в файле " + filename);
            }
        }
        if (!hasSize){
            throw std::runtime_error("В файле " + filename + " не задан размер поля");
        }
        if (!hasPlayer){
            throw std::runtime_error("В файле " + filename + " не задан старт игрока");
        }
        try{
            LevelCreator creator;
            std::unique_ptr<Game> check = creator.createLevel(level);
            check->addPlayer(level.playerStart, std::make_unique<Robot>(1, 1, 0, 1, 1, 1, Side::friendly));
        }catch (const std::exception& error){
            throw std::runtime_error("Уровень " + filename + ": " + error.what());
        }
        levels.push_back(level);   
    }
}

LevelData FixLevels::makeLevel(int levelNumber){
    if (!hasLevel(levelNumber)){
        throw std::invalid_argument("Такого уровня не существует");
    }
    return levels[levelNumber-1];
}

bool FixLevels::hasLevel(int levelNumber) const{
    return levelNumber >= 1 && levelNumber <= static_cast<int>(levels.size());
}

GameMode FixLevels::getMode() const{
    return GameMode::fixLevels;
}