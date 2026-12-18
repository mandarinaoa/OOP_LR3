#include "StandartStyle.h"

char StandartStyle::symbol(DisplaySwitch, DisplayThing thing) const{
    switch (thing){
        case DisplayThing::player:
            return '@';
        case DisplayThing::ally:
            return 'A';
        case DisplayThing::enemy:
            return 'E';
        case DisplayThing::factory:
            return 'F';
        case DisplayThing::wall:
            return '#';
        case DisplayThing::floor:
            return '.';
        case DisplayThing::hidden:
            return '?';
        case DisplayThing::statusCell:
            return '.';
    }
    return '?';
}

DisplayColor StandartStyle::color(DisplaySwitch mode, DisplayThing thing) const{
    if (mode == DisplaySwitch::highlightEnemies && thing == DisplayThing::enemy){
        return DisplayColor::red;
    }
    if (mode == DisplaySwitch::highlightImpassable && (thing == DisplayThing::wall || thing == DisplayThing::factory)){
        return DisplayColor::redOnYellow;
    }

    if (mode == DisplaySwitch::highlightStatusCells && thing == DisplayThing::statusCell){
        return DisplayColor::blue;
    }
    return DisplayColor::normal;
}

std::string StandartStyle::getLoadError() const{
    return "";
}