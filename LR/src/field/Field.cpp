#include "Field.h"
#include "Robot.h"
#include <stdexcept>

Field::Field(int width, int height):height(height), width(width){
    if (height < MIN_SIZE || height > MAX_SIZE || width < MIN_SIZE || width > MAX_SIZE){
        throw std::invalid_argument("Размер поля должен быть от 5x5 до 30x30");
    }
    field = std::vector<std::vector<Cell>> (height, std::vector<Cell>(width, Cell(CellType::passable)));
    robotsField = std::vector<std::vector<Robot*>> (height, std::vector<Robot*>(width, nullptr));

}

int Field::getHeight() const{
    return height;
}

int Field::getWidth() const{
    return width;
}

bool Field::posInField(Coordinates pos) const{
    return pos.getX() >= 0 && pos.getX() < width && pos.getY() >= 0 && pos.getY() < height;
}

bool Field::posIsPassable(Coordinates pos) const{
    if (posInField(pos)){
        return field[pos.getY()][pos.getX()].canGo();
    }else{
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
}

void Field::changeCellType(Coordinates pos, CellType newType){
    if (!posInField(pos)){
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
    if (whoInCell(pos) != nullptr && !Cell(newType).canGo()){
        throw std::invalid_argument("Нельзя сделать клетку непроходимой, пока на ней стоит робот");
    }
    field[pos.getY()][pos.getX()].setType(newType);
}

Robot* Field::whoInCell(Coordinates pos) const{
    if (posInField(pos)){
        return robotsField[pos.getY()][pos.getX()];
    }else{
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
}

bool Field::putRobot(Coordinates pos, Robot* robot){
    if (posInField(pos) && robot != nullptr){
        if (posIsPassable(pos) && whoInCell(pos)==nullptr){
            robotsField[pos.getY()][pos.getX()] = robot;
            return true;
        }else{
            return false;
        }
    }else{
        throw std::invalid_argument("Позиция должна быть внутри поля и указатель на робота не пустой");
    }
}

bool Field::removeRobot(Coordinates pos){
    if (whoInCell(pos) != nullptr){
        robotsField[pos.getY()][pos.getX()] = nullptr;
        return true;
    }else{
        return false;
    }
}

bool Field::moveRobot(Coordinates pos, Coordinates newPos){
    if (posInField(pos) && posInField(newPos)){
        Robot* robot = whoInCell(pos);
        if (!(!(pos == newPos) && robot != nullptr)) {return false;}
        if (!(putRobot(newPos, robot))){return false;}
        removeRobot(pos);
        return true;
    }else{
        throw std::invalid_argument("Исходная и целевая клетка должны быть внутри поля");
    }
}

std::optional<Coordinates> Field::posRobot(Robot *robot) const{
    if (robot == nullptr){
        return std::nullopt;
    }    
    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            if (robotsField[y][x] == robot){
                return Coordinates(x, y);
            }
        }
    }
    return std::nullopt;
}

CellType Field::getCellType(Coordinates pos) const{
    if (!posInField(pos)){
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
    return field[pos.getY()][pos.getX()].getType();
}

void Field::addCellStatus(Coordinates pos, StatusType status){
    if (!posInField(pos)){
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
    field[pos.getY()][pos.getX()].addStatus(status);
}

const std::vector<StatusType>& Field::getCellStatuses(Coordinates pos) const{
    if (!posInField(pos)){
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
    return field[pos.getY()][pos.getX()].getStatuses();
}

void Field::removeCellStatus(Coordinates pos, int index){
    if (!posInField(pos)){
        throw std::invalid_argument("Позиция должна быть внутри поля");
    }
    field[pos.getY()][pos.getX()].removeStatus(index);
}