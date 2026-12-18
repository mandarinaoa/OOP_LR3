#pragma once
#include "StatusType.h"

class Status{
public:
    virtual StatusType getType() const = 0;
    virtual int getValue() const = 0;
    virtual void mergeWith(const Status& other) = 0;
    virtual bool isFinished() const = 0;
    virtual int endOfTurn() = 0;
    virtual int absorbDamage(int damage) = 0;
    virtual bool blocksMovement() const = 0;
    virtual bool blocksAbilities() const = 0;
    virtual void attemptUseAbility() = 0;
    virtual ~Status() = 0;
};