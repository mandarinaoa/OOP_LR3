#pragma once
#include "Visualizer.h"
#include "Coordinates.h"
#include "Command.h"
#include "InputCommand.h"
#include "RunnerResult.h"
#include "ChoiceVisual.h"

class Game;

class GameRunner{
    Game& game;
    InputCommand& input;
    ChoiceVisual& visualizer;
    int askNumber(int minValue, int maxValue);
    Coordinates askCoordinates();
    void chooseStartingAbility();
    void chooseImprovement();
    void useAbility();
    void processCommand(Command command);
public:
    GameRunner(Game& game, InputCommand& input, ChoiceVisual& visualizer);
    RunnerResult run();
};