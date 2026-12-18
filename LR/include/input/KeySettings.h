#pragma once
#include "Command.h"
#include <map>
#include <string>
#include <optional>

class KeySettings {
    std::map<char, Command> settings;
    void setDefault();
public:
    KeySettings();
    bool loadFromFile(const std::string& filename);
    std::optional<Command> getCommand(char key) const;
    const std::map<char, Command>& getSettings() const;
};