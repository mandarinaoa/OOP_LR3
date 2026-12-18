#pragma once
#include "Status.h"
#include <memory>
#include <vector>

class StatusSet{
    std::vector<std::unique_ptr<Status>> statuses;
    void removeFinished();
public:
    void add(std::unique_ptr<Status> status);
    int processTurnEnd();
    int absorbDamage(int damage);
    bool blocksMovement() const;
    bool registerAbilityAttempt();
    bool hasStatus(StatusType type) const;
    int getValue(StatusType type) const;
    void clear();
};