#include "KeySettings.h"
#include <fstream>
#include <sstream>
#include <set>

KeySettings::KeySettings(){
    setDefault();
}

void KeySettings::setDefault(){
    settings = {
        {'w', Command::up}, 
        {'s', Command::down},
        {'a', Command::left},
        {'d', Command::right},
        {'p', Command::skipTurn},
        {'e', Command::useAbility},
        {'m', Command::switchDisplay},
        {'k', Command::saveGame},
        {'l', Command::loadGame},
        {'q', Command::exitToMune}
    };
}


bool KeySettings::loadFromFile(const std::string& filename){
    setDefault();
    std::ifstream file(filename);
    if (!file.is_open()){
        return false;
    }
    std::map<std::string, Command> commands = {
        {"up", Command::up},
        {"down", Command::down},
        {"left", Command::left},
        {"right", Command::right},
        {"skip", Command::skipTurn},
        {"ability", Command::useAbility},
        {"display", Command::switchDisplay},
        {"save", Command::saveGame},
        {"load", Command::loadGame},
        {"menu", Command::exitToMune}
    };
    std::map<char, Command> newSettings;
    std::set<Command> usedCommands;
    std::string line;
    while (std::getline(file, line)){
        std::stringstream stream(line);
        std::string name;
        std::string keyText;
        std::string other;
        if (!(stream >> name)){
            continue;
        }
        if (!(stream >> keyText) || stream >> other){
            return false;
        }
        if (keyText.size() != 1){
            return false;
        }
        if (commands.count(name) == 0){
            return false;
        }
        char key = keyText[0];
        if (key < 'a' || key > 'z'){
            return false;
        }
        Command command = commands[name];
        if (newSettings.count(key) != 0 || usedCommands.count(command) != 0){
            return false;
        }
        newSettings[key] = command;
        usedCommands.insert(command);
    }
    if (usedCommands.size() != commands.size()){
        return false;
    }
    settings = newSettings;
    return true;
}

std::optional<Command> KeySettings::getCommand(char key) const{
    if (settings.count(key) == 0){
        return std::nullopt;
    }
    return settings.at(key);
}

const std::map<char, Command>& KeySettings::getSettings() const{
    return settings;
}