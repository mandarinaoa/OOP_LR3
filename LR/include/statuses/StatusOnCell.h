#pragma once
#include "StatusType.h"
#include "Coordinates.h"
#include <array>
#include <memory>

class Field;
class Robot;
class Status;
class Randomizer;

class StatusOnCell{
    Randomizer& randomizer;
    static constexpr int SLOWDOWN_TURNS = 2;
    static constexpr int BURNING_TURNS = 3;
    static constexpr int SHIELD_AMOUNT = 20;
    static constexpr int WEIGHT_NO_STATUS = 60;
    static constexpr int WEIGHT_ONE_STATUS = 28;
    static constexpr int WEIGHT_TWO_STATUSES = 12;
public:
    static constexpr std::array<StatusType, 4> STATUS_TYPES = {
        StatusType::slowdown, StatusType::overload, StatusType::burning, StatusType::shield
    };
    StatusOnCell(Randomizer& randomizer);
    void placeStatuses(Field& feild, int statusesCnt = 0);
    void robotStepOnCell(Field& feild, Robot& robot, Coordinates pos);
    std::unique_ptr<Status> createStatus(StatusType type, int value = -1) const;
    void giveRandomStatus(Robot& robot);
};