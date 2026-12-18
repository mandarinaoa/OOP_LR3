#pragma once
#include "CellType.h"
#include "StatusType.h"
#include <vector>

class Cell{
    CellType type;
    std::vector<StatusType> statuses;
public:
    static constexpr int MAX_STATUSES = 2;
    Cell(CellType type);
    CellType getType() const;
    bool canGo() const;
    void setType(CellType newType);
    void addStatus(StatusType status);
    const std::vector<StatusType>& getStatuses() const;
    void removeStatus(int index);
};