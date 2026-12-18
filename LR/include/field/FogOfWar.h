#pragma once
#include "Coordinates.h"
#include <vector>

class Field;

class FogOfWar{
    int width;
    int height;
    std::vector<std::vector<bool>> visibleNow;
    std::vector<std::vector<bool>> discovered;
    bool isInside(Coordinates pos) const;
    void clearVisible();
    void markCell(const Field& field, Coordinates pos);
public:
    FogOfWar(int width, int height);
    void update(const Field& field, Coordinates center, int radius);
    bool isVisible(Coordinates pos) const;
    bool isDiscovered(Coordinates pos) const;
    
    void noteOpenCells(Coordinates pos);
};