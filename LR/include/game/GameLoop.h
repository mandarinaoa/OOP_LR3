#pragma once
#include "Game.h"
#include "GameRunner.h"
#include "LevelCreator.h"
#include "LevelStrategy.h"
#include "Robot.h"
#include "Visualizer.h"
#include "InputCommand.h"
#include "SaveSystem.h"
#include "SaveFile.h"
#include "LoadedGame.h"
#include "RunnerResult.h"
#include "CheckLevel.h"
#include "ChoiceVisual.h"
#include <memory>
#include <string>
#include <stdexcept>
#include <utility>
#include <optional>


template <class Strategy>
class GameLoop{
    static constexpr int PLAYER_HEALTH = 100;
    static constexpr int PLAYER_ATTACK = 20;
    static constexpr int PLAYER_ENERGY = 50;
    static constexpr int PLAYER_EXP_TO_RANK_UP = 10;
    Strategy strategy;
    LevelCreator creator;
    SaveSystem saveSystem;
    SaveFile saveFile;
    CheckLevel checkLevel;
    InputCommand& input;
    ChoiceVisual& visualizer;
    std::unique_ptr<Robot> createPlayer() const{
        return std::make_unique<Robot>(PLAYER_HEALTH, PLAYER_HEALTH, PLAYER_ATTACK,
            PLAYER_ENERGY, PLAYER_ENERGY, PLAYER_EXP_TO_RANK_UP, Side::friendly);
    }
    std::optional<LoadedGame> play(std::unique_ptr<Game> game, int levelNumber){
        while(strategy.hasLevel(levelNumber)){
            RunnerResult result;
            {GameRunner runner (*game, input, visualizer);
            result = runner.run();}
            if (result == RunnerResult::exitToMenu){
                return std::nullopt;
            }
            if(result == RunnerResult::saveRequest){
                try{
                    SaveData data = saveSystem.collectData(*game, strategy.getMode(), levelNumber);
                    saveFile.write(data);
                    visualizer.printMessage("Игра сохранена");
                }catch(const std::exception& error){
                    visualizer.printMessage(std::string("Ошибка сохранения ") + error.what());
                }
                continue;
            }
            if (result == RunnerResult::loadRequest){
                try{
                    SaveData data = saveFile.read();
                    if (!checkLevel.hasLevel(data.mode, data.levelNumber)){
                        throw std::runtime_error("Указанный уровень не существует");
                    }
                    std::unique_ptr<Game> loaded = saveSystem.restore(data);
                    if (data.mode != strategy.getMode()){
                        return LoadedGame{data.mode, data.levelNumber, std::move(loaded)};
                    }
                    game = std::move(loaded);
                    levelNumber = data.levelNumber;
                    visualizer.printMessage("Игра загружена");
                }catch(const std::exception& error){
                    visualizer.printMessage(std::string("Ошибка загрузки ") + error.what() + std::string(" Текущая игра продолжается"));
                }
                continue;
            }
            if (game->getStatus() == GameStatus::defeat){
                visualizer.printMessage("Поражение. Игра окончена.");
                return std::nullopt;
            }
            if (game->getStatus() != GameStatus::victory){
                return std::nullopt;
            }
            visualizer.printMessage(
                "Уровень " + std::to_string(levelNumber) +
                " пройден!");
            levelNumber++;
            if (!strategy.hasLevel(levelNumber)){
                visualizer.printMessage(
                    "Все уровни пройдены! Победа!");
                return std::nullopt;
            }
            LevelData nextData = strategy.makeLevel(levelNumber);
            std::unique_ptr<Game> nextGame = creator.createLevel(nextData, game->getDifficulty());
            game->transferPlayer(*nextGame, nextData.playerStart);
            game = std::move(nextGame);
        }
        return std::nullopt;
    }
public:
    GameLoop(InputCommand& input, ChoiceVisual& visualizer)
    :input(input), visualizer(visualizer){}

    std::optional<LoadedGame> makeNewGame(const DifficultySettings& settings){
        int levelNumber = 1;
        if (!strategy.hasLevel(levelNumber)){
            throw std::logic_error("Нет уровнеей для запуска игры");
        }
        LevelData data = strategy.makeLevel(levelNumber);
        std::unique_ptr<Game> game = creator.createLevel(data, settings);
        game->addPlayer(data.playerStart, createPlayer());
        return play(std::move(game), levelNumber);
    }

    std::optional<LoadedGame> continueLoaded(LoadedGame loaded){
        if (loaded.mode != strategy.getMode() || !strategy.hasLevel(loaded.levelNumber) || !loaded.game){
            throw std::logic_error("Некорректная загруженная игра");
        }
        visualizer.printMessage("Игра загружена");
        return play(std::move(loaded.game), loaded.levelNumber);
    }
};
