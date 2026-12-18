#include "MainMenu.h"
#include "GameLoop.h"
#include "FixLevels.h"
#include "RandomLevels.h"
#include "EndlessMode.h"
#include "Randomizer.h"
#include <exception>
#include <optional>

MainMenu::MainMenu():input("settings.txt"){}

void MainMenu::startNewGame(){
    visualizer.printModeMenu();
    std::optional<int> choice = input.readNumber(0, 3);
    while (!choice.has_value()){
        visualizer.printMessage("Введите число от 0 до 3");
        choice = input.readNumber(0, 3);
    }
    if (choice.value() == 0){
        return;
    }
    chooseDifficulty();
    switch (choice.value()){
        case 1:
            play(GameMode::fixLevels);
            break;
        case 2:
            play(GameMode::randomLevels);
            break;
        case 3:
            play(GameMode::endlessMode);
            break;
    }
}

void MainMenu::run(){
    if (!visualizer.getLoadError().empty()){
        visualizer.printMessage("Некорректный файл отображения: " + visualizer.getLoadError() + ". Используется стандартное отображение.");
    }
    if (!input.isSettingsLoaded()){
        visualizer.printMessage("Некорреткный файл управления. Используется управление по умолчанию.");
    }
    bool running = true;
    while (running){
        visualizer.printMainMenu();
        std::optional<int> choice = input.readNumber(1, 3);
        if (!choice.has_value()){
            visualizer.printMessage("Введите число от 1 до 3");
            continue;
        }
        try{
            switch(choice.value()){
                case 1:
                    startNewGame();
                    break;
                case 2:
                    loadGame();
                    break;
                case 3:
                    running = false;
                    break;
            }
        }
        catch (const std::exception& error){
            visualizer.printMessage(error.what());
        }
    }
}

void MainMenu::play(GameMode mode, std::optional<LoadedGame> loaded){
    bool playing = true;
    while (playing){
        switch(mode){
            case GameMode::fixLevels:
                loaded = runMode<FixLevels>(std::move(loaded));
                break;
            case GameMode::randomLevels:
                loaded = runMode<RandomLevels<CheckLevel::RANDOM_LEVELS_CNT>>(std::move(loaded));
                break;
            case GameMode::endlessMode:
                loaded = runMode<EndlessMode>(std::move(loaded));
                break;
            default:
                throw std::invalid_argument(
                    "Неизвестный режим игры");
        }
        if (loaded.has_value()){
            mode = loaded.value().mode;
        }else{
            playing = false;
        }
    }
}

void MainMenu::loadGame(){
    SaveFile saveFile;
    SaveSystem saveSystem;
    SaveData data = saveFile.read();
    if(!checkLevel.hasLevel(data.mode, data.levelNumber)){
        throw std::runtime_error("Указанный уровень не существует");
    }
    std::unique_ptr<Game> game = saveSystem.restore(data);
    LoadedGame loaded{data.mode, data.levelNumber, std::move(game)};
    play(data.mode, std::move(loaded));

}

void MainMenu::chooseDifficulty(){
    visualizer.printDifficultyMenu();
    std::optional<int> choice = input.readNumber(1, 3);
    while (!choice.has_value()){
        visualizer.printMessage("Введите число от 1 до 3");
        choice = input.readNumber(1, 3);
    }
    Difficulty difficulty = static_cast<Difficulty>(choice.value() - 1);
    Randomizer randomizer;
    newGameSettings = DifficultySettings(difficulty, randomizer);
}