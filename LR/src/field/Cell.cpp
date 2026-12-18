#include "Cell.h"
#include <stdexcept>

Cell::Cell(CellType type):type(type){}

CellType Cell::getType() const{
    return this->type;
}

bool Cell::canGo() const{
    return this->type == CellType::passable;
}
   
void Cell::setType(CellType newType){
    this->type = newType;
    if (!canGo()){
        statuses.clear();
    }
}


void Cell::addStatus(StatusType status){
    if (!canGo()){
        throw std::logic_error("Статус можно добавить только на проходимую клетку");
    }
    if (static_cast<int>(statuses.size()) >= MAX_STATUSES){
        throw std::logic_error("На клетке не может быть больше двух статусов");
    }
    statuses.push_back(status);
}

const std::vector<StatusType>& Cell::getStatuses() const{
    return statuses;
}

void Cell::removeStatus(int index){
    if (index < 0 || index >= static_cast<int>(statuses.size())){
        throw std::invalid_argument("Неверный номер статуса клетки");
    }
    statuses.erase(statuses.begin() + index);
}