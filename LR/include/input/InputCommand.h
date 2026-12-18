#pragma once
#include "KeySettings.h"
#include "Coordinates.h"
#include <optional>
#include <string>

class InputCommand{
    KeySettings keySettings;
    bool settingsLoaded;
    char readKey() const;
public:
    InputCommand(const std::string& filename);
    bool isSettingsLoaded() const;
    std::optional<Command> readCommand() const;
    std::optional<int> readNumber(int minVal, int maxVal) const;
    std::optional<Coordinates> readCoordinates() const;
    const std::map<char, Command>& getSettings() const;
};