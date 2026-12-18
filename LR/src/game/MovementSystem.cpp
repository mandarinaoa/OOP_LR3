#include "MovementSystem.h"
#include "Robot.h"
#include "Field.h"
#include "StatusOnCell.h"
#include <optional>
#include <stdexcept>

MovementSystem::MovementSystem(StatusOnCell& statusOnCell):statusOnCell(statusOnCell){}

Coordinates MovementSystem::targetCell(Coordinates pos, Direction dir) const{
    switch(dir){
        case Direction::up:
            return Coordinates(pos.getX(), pos.getY()-1);
        case Direction::right:
            return Coordinates(pos.getX()+1, pos.getY());
        case Direction::down:
            return Coordinates(pos.getX(), pos.getY()+1);
        case Direction::left:
            return Coordinates(pos.getX()-1, pos.getY());
    }
    throw std::invalid_argument("Неизвестное направление");
}

ActionResult MovementSystem::move(Field& field, Robot* robot, Direction dir){
    if (robot == nullptr || !robot->isAlive()){
        throw std::invalid_argument("Ошибка вызова робота");
    }
    if (!robot->canMove()){
        return ActionResult::movementBlocked;
    }
    std::optional<Coordinates> curPos = field.posRobot(robot);
    if (!curPos.has_value()){
        throw std::invalid_argument("Робота нет на поле");
    }
    Coordinates targetPos = targetCell(curPos.value(), dir);
    if (!field.posInField(targetPos)){
        return ActionResult::wayClosed;
    }
    Robot* other = field.whoInCell(targetPos);
    if (other != nullptr){
        bool interacted = robot->interaction(*other);
        if (!other->isAlive()){
            field.removeRobot(targetPos);
        }
        if (interacted){
            return ActionResult::interactionCompleted;
        }
        return ActionResult::interactionFailed;
    }
    
    if (!field.posIsPassable(targetPos)){
        return ActionResult::wayClosed;
    }
    if (!field.moveRobot(curPos.value(), targetPos)){
        throw std::logic_error("Не удалось переместить робота");
    }
    statusOnCell.robotStepOnCell(field, *robot, targetPos);
    return ActionResult::moved;
}
