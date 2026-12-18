#pragma once
#include "Coordinates.h"
#include "ActionResult.h"
#include "DisplaySwitch.h"
#include "AbilityType.h"
#include "Command.h"
#include "DifficultySettings.h"
#include "StandartStyle.h"
#include "FileStyle.h"
#include "DisplayThing.h"
#include "DisplayColor.h"
#include "DisplaySwitch.h"
#include "Field.h"
#include "Robot.h"
#include "CellType.h"
#include "FogOfWar.h"
#include <iostream>
#include <map>
#include <string>
#include <vector>

class Field;
class Robot;
class FogOfWar;
class Ability;

template <class Style>
class Visualizer{
    DisplayThing symbForVisibleCell(const Field& field, const Robot* player, Coordinates pos) const;
    DisplayThing symbForRememberedCell(const Field& field, Coordinates pos) const;
    DisplayThing symbForCell(const Field& field, const FogOfWar& fog, const Robot* player, Coordinates pos) const;
    void printColumnNumbers(int width) const;
    void printRow(const Field& field, const FogOfWar& fog, const Robot* player, int y) const;

    Style style;
    DisplaySwitch mode = DisplaySwitch::standard;
    static constexpr const char* COLOR_RESET = "\033[0m";
    static constexpr const char* COLOR_RED = "\033[31m";
    static constexpr const char* COLOR_GREEN = "\033[32m";
    static constexpr const char* COLOR_BLUE = "\033[34m";
    static constexpr const char* COLOR_YELLOW = "\033[33m";
    static constexpr const char* COLOR_WHITE = "\033[37m";
    static constexpr const char* COLOR_RED_ON_YELLOW = "\033[31;43m";
    DisplayColor cellColor(const Field& field, const FogOfWar& fog, Coordinates pos, DisplayThing thing) const;
    const char* colorCode(DisplayColor color) const;    
    std::string abilityName(AbilityType type) const;
    std::string modeName() const;

    std::string commandName(Command command) const;

    std::string difficultyName(Difficulty difficulty) const;
    std::string modifierName(Modifier modifier) const;
public:
    void draw(const Field& field, const FogOfWar& fog, const Robot* player) const;
    void printActionResult(ActionResult result) const;

    void printMessage(const std::string& message) const;
    void printPlayerInfo(const Robot& player) const;
    void printAbilityTypes(const std::vector<AbilityType>& types) const;
    void printAbilities(const Robot& player) const;
    void printImprovementMenu(const Robot& player, const std::vector<AbilityType>& newTypes, const std::vector<int>& upgradeIndices) const;
    void nextMode();

    void printSettings(const std::map<char, Command>& settings) const;
    void printMainMenu() const;
    void printModeMenu() const;

    void printDifficultyMenu() const;
    void printDifficulty(const DifficultySettings& settings) const;

    std::string getLoadError() const;
};