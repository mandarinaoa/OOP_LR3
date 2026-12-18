#include "InputCommand.h"
#include <iostream>
#include <string>
#include <stdexcept>
#ifdef _WIN32
#include <conio.h>
#endif
#include <sstream>

InputCommand::InputCommand(const std::string& filename){
    settingsLoaded = keySettings.loadFromFile(filename);
}

bool InputCommand::isSettingsLoaded() const{
    return settingsLoaded;
}


char InputCommand::readKey() const{
#ifdef _WIN32
    int key = _getch();
    if (key == 0 || key == 224){
        _getch();
        return '\0';
    }
    return static_cast<char>(key);
#else
 std::string line;
    if (!std::getline(std::cin, line)){
        throw std::runtime_error("Ввод закрыт");
    }
    if (line.empty()){
        return '\0';
    }
    return line[0];
#endif
}

std::optional<Command> InputCommand::readCommand() const{
    return keySettings.getCommand(readKey());
}

std::optional<int> InputCommand::readNumber(int minVal, int maxVal) const{
    std::string line;
    if (!std::getline(std::cin, line)){
        throw std::runtime_error("Ввод закрыт");
    }
    std::stringstream stream(line);
    int number;
    std::string other;
    if (!(stream >> number) || stream >> other){
        return std::nullopt;
    }
    if (number < minVal || number > maxVal){
        return std::nullopt;
    }
    return number;
}

std::optional<Coordinates> InputCommand::readCoordinates() const{
    std::string line;
    if (!std::getline(std::cin, line)){
        throw std::runtime_error("Ввод закрыт");
    }
    std::stringstream stream(line);
    int x, y;
    std::string other;
    if (!(stream >> x >> y) || stream >> other){
        return std::nullopt;
    }
    return Coordinates(x, y);
}

const std::map<char, Command>& InputCommand::getSettings() const{
    return keySettings.getSettings();
}