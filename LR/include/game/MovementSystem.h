#pragma once
#include "Direction.h"
#include "ActionResult.h"
#include "Coordinates.h"

class Field;
class Robot;
class StatusOnCell;

class MovementSystem{
    StatusOnCell& statusOnCell;
    Coordinates targetCell(Coordinates pos, Direction dir) const;
public:
    MovementSystem(StatusOnCell& statusOnCell);
    ActionResult move(Field& field, Robot* robot, Direction dir);
};