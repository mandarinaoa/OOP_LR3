#pragma once
#include "StandartStyle.h"
#include <string>
#include <vector>

class FileStyle{
    struct LineStyle{
        DisplaySwitch mode;
        DisplayThing thing;
        char symbol;
        DisplayColor color;
    };
    StandartStyle standart;
    std::vector<LineStyle> lines;
    std::string loadError;
    void loadFromFile(const std::string& filename);
    const LineStyle* findLine(DisplaySwitch mode, DisplayThing thing) const;
public:
    FileStyle(const std::string& filename = "display.txt");
    char symbol(DisplaySwitch mode, DisplayThing thing) const;
    DisplayColor color(DisplaySwitch mode, DisplayThing thing) const;
    std::string getLoadError() const;
};