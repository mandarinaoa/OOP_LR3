#pragma once
#include "DisplayThing.h"
#include "DisplayColor.h"
#include "DisplaySwitch.h"
#include <string>

class StandartStyle{
public:
    char symbol(DisplaySwitch mode, DisplayThing thing) const;
    DisplayColor color(DisplaySwitch mode, DisplayThing thing) const;
    std::string getLoadError() const;
};