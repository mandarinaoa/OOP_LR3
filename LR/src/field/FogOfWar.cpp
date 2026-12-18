#include "FogOfWar.h"
#include "Field.h"
#include <stdexcept>

FogOfWar::FogOfWar(int width, int height)
    :width(width),
    height(height),
    visibleNow(height, std::vector<bool>(width, false)),
    discovered(height, std::vector<bool>(width, false)){}

bool FogOfWar::isInside(Coordinates pos) const{
    return pos.getX() >= 0 && pos.getX() < width && pos.getY() >= 0 && pos.getY() < height;
}

void FogOfWar::clearVisible(){
    for (auto& row : visibleNow){
        row.assign(width, false);
    }
}

void FogOfWar::markCell(const Field& field, Coordinates pos){
    visibleNow[pos.getY()][pos.getX()] = true;
    if (field.getCellType(pos) != CellType::passable){
        discovered[pos.getY()][pos.getX()] = true;
    }
}

void FogOfWar::update(const Field& field, Coordinates center, int radius){
    if (radius < 0){
        throw std::invalid_argument("Радиус видимости не может быть отрицательным");
    }
    clearVisible();
    for (int y = center.getY() - radius; y <= center.getY() + radius; y++){
        for (int x = center.getX() - radius; x <= center.getX() + radius; x++){
            Coordinates pos(x, y);
            if (isInside(pos)){
                markCell(field, pos);
            }
        }
    }
}

bool FogOfWar::isVisible(Coordinates pos) const{
    if (!isInside(pos)){
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
    return visibleNow[pos.getY()][pos.getX()];
}

bool FogOfWar::isDiscovered(Coordinates pos) const{
    if (!isInside(pos)){
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
    return discovered[pos.getY()][pos.getX()];
}

void FogOfWar::noteOpenCells(Coordinates pos){
    if (!isInside(pos)){
        throw std::invalid_argument("Клетка нахоится вне поля");
    }
    discovered[pos.getY()][pos.getX()] = true;
}