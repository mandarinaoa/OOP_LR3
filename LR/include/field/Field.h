#pragma once
#include "Cell.h"
#include "Coordinates.h"
#include <vector>
#include <exception>
#include <optional>

class Robot;

class Field{
    int height;
    int width;
    std::vector<std::vector<Cell>> field;
    std::vector<std::vector<Robot*>> robotsField;
    static constexpr int MAX_SIZE = 30;
    static constexpr int MIN_SIZE = 5;
public:
    Field(int width, int height);
    int getHeight() const;
    int getWidth() const;
    bool posInField(Coordinates pos) const;
    bool posIsPassable(Coordinates pos) const;
    void changeCellType(Coordinates pos, CellType newType);
    Robot* whoInCell(Coordinates pos) const;
    bool putRobot(Coordinates pos, Robot* robot);
    bool removeRobot(Coordinates pos);
    bool moveRobot(Coordinates pos, Coordinates newPos);
    std::optional<Coordinates> posRobot(Robot* robot) const;
    CellType getCellType(Coordinates pos) const;
    void addCellStatus(Coordinates pos, StatusType status);
    const std::vector<StatusType>& getCellStatuses(Coordinates pos) const;
    void removeCellStatus(Coordinates pos, int index);
};