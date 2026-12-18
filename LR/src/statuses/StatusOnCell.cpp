#include "StatusOnCell.h"
#include "Field.h"
#include "Robot.h"
#include "Randomizer.h"
#include "SlowdownStatus.h"
#include "OverloadStatus.h"
#include "BurningStatus.h"
#include "ShieldStatus.h"
#include <stdexcept>
#include <vector>

StatusOnCell::StatusOnCell(Randomizer& randomizer):randomizer(randomizer){}

void StatusOnCell::placeStatuses(Field& field, int statusesCnt){
    if (statusesCnt < 0 || statusesCnt > WEIGHT_NO_STATUS){
        throw std::invalid_argument("Неверное увеличение вероятности статусов");
    }
    std::vector<int> cntWeights = {WEIGHT_NO_STATUS - statusesCnt, WEIGHT_ONE_STATUS  - statusesCnt/2, WEIGHT_TWO_STATUSES + statusesCnt/2};
    for (int y = 0; y < field.getHeight(); y++){
        for (int x = 0; x < field.getWidth(); x++){
            Coordinates pos(x, y);
            if (!field.posIsPassable(pos)){
                continue;
            }
            int statusCnt = randomizer.chooseByProbability(cntWeights);
            for (int i = 0; i < statusCnt; i++){
                int indexType = randomizer.randInt(0, 3);
                field.addCellStatus(pos, STATUS_TYPES[indexType]);
            }
        }
    }
}


void StatusOnCell::robotStepOnCell(Field& field, Robot& robot, Coordinates pos){
    std::vector<StatusType> cellStatuses = field.getCellStatuses(pos);
    if (cellStatuses.empty()){
        return;
    }
    for (StatusType type : cellStatuses){
        robot.addStatus(createStatus(type));
    }
    int removedIndex = randomizer.randInt(0, static_cast<int>(cellStatuses.size())-1);
    field.removeCellStatus(pos, removedIndex);
}

std::unique_ptr<Status> StatusOnCell::createStatus(StatusType type, int value) const{
    if (value != -1 && value <= 0){
        throw std::invalid_argument("Некорректное значение статуса");
    }
    switch (type){
        case StatusType::slowdown:
            return std::make_unique<SlowdownStatus>(value == -1 ? SLOWDOWN_TURNS : value);
        case StatusType::overload:
            if (value != 1 && value != -1){
                throw std::invalid_argument ("Некорректное значение перегрузки");
            }
            return std::make_unique<OverloadStatus>();
        case StatusType::burning:
            return std::make_unique<BurningStatus>(value == -1 ? BURNING_TURNS : value);
        case StatusType::shield:
            return std::make_unique<ShieldStatus>(value == -1 ? SHIELD_AMOUNT : value);
    }
    throw std::invalid_argument("Неизвсетный статус");
}

void StatusOnCell::giveRandomStatus(Robot& robot){
    int index = randomizer.randInt(0, static_cast<int>(STATUS_TYPES.size()) - 1);
    robot.addStatus(createStatus(STATUS_TYPES[index]));
}
