#pragma once
#include "InputCommand.h"
#include "Visualizer.h"
#include "LoadedGame.h"
#include "CheckLevel.h"
#include "GameLoop.h"
#include "DifficultySettings.h"
#include "ChoiceVisual.h"
#include <optional>


class MainMenu{
    InputCommand input;
    ChoiceVisual visualizer;
    CheckLevel checkLevel;
    DifficultySettings newGameSettings;
    template <class Strategy>
    std::optional<LoadedGame> runMode(std::optional<LoadedGame> loaded = std::nullopt){
        GameLoop<Strategy> loop(input, visualizer);
        if(loaded.has_value()){
            return loop.continueLoaded(std::move(loaded.value()));
        }
        return loop.makeNewGame(newGameSettings);
    }
    void play(GameMode mode, std::optional<LoadedGame> loaded = std::nullopt);
    void chooseDifficulty();
    void startNewGame();
    void loadGame();
public:
    MainMenu();
    void run();
};