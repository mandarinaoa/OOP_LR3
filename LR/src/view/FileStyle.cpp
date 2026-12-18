#include "FileStyle.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

FileStyle::FileStyle(const std::string& filename){
    try{
        loadFromFile(filename);
    }
    catch (const std::runtime_error& error){
        lines.clear();
        loadError = error.what();
    }
}

const FileStyle::LineStyle* FileStyle::findLine(DisplaySwitch mode, DisplayThing thing) const{
    for (const LineStyle& line : lines){
        if (line.mode == mode && line.thing == thing){
            return &line;
        }
    }
    return nullptr;
}

void FileStyle::loadFromFile(const std::string& filename){
    std::ifstream file(filename);
    if (!file.is_open()){
        throw std::runtime_error("Не удалось открыть файл");
    }
    std::string line;
    while (std::getline(file, line)){
        std::stringstream stream(line);
        int mode, thing, color;
        std::string symbol;
        std::string other;
        if (!(stream >> mode >> thing >> symbol >> color) || (stream >> other)){
            throw std::runtime_error("Некорректная строка в файле");
        }
        if (mode < 0 || mode > static_cast<int>(DisplaySwitch::highlightStatusCells)){
            throw std::runtime_error("Некорректный режим отображения");
        }
        if (thing < 0 || thing > static_cast<int>(DisplayThing::statusCell)){
            throw std::runtime_error("Некорректная сущность");
        }
        if (color < 0 || color > static_cast<int>(DisplayColor::normal)){
            throw std::runtime_error("Некорректный цвет");
        }
        if (symbol.size() != 1 || symbol[0] < 33 || symbol[0] > 126){
            throw std::runtime_error("Некорректный символ");
        }
        DisplaySwitch displayMode = static_cast<DisplaySwitch>(mode);
        DisplayThing displayThing = static_cast<DisplayThing>(thing);

        if (findLine(displayMode, displayThing) != nullptr){
            throw std::runtime_error("Настройка отображения повторяется");
        }
        lines.push_back(LineStyle{
            displayMode,
            displayThing,
            symbol[0],
            static_cast<DisplayColor>(color)
        });
    }
    if (file.bad()){
        throw std::runtime_error("Ошибка чтения файла отображения");
    }
}

char FileStyle::symbol(DisplaySwitch mode, DisplayThing thing) const{
    const LineStyle* line = findLine(mode, thing);
    if (line != nullptr){
        return line->symbol;
    }
    line = findLine(DisplaySwitch::standard, thing);
    if (line != nullptr){
        return line->symbol;
    }
    return standart.symbol(mode, thing);
}

DisplayColor FileStyle::color(DisplaySwitch mode, DisplayThing thing) const{
    const LineStyle* line = findLine(mode, thing);
    if (line != nullptr){
        return line->color;
    }
    return standart.color(mode, thing);
}

std::string FileStyle::getLoadError() const{
    return loadError;
}