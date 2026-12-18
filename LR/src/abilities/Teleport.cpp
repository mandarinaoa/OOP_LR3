#include "Teleport.h"
#include "Field.h"
#include <stdexcept>

AbilityType Teleport::getType() const{
    return AbilityType::teleport;
}

int Teleport::getLevel() const{
    return level;
}

int Teleport::getSpendEnergy()const{
    return START_ENERGY_SPEND - ENERGY_STEP*level;
}

bool Teleport::needsTarget() const{
    return true;
}

bool Teleport::movesRobot() const{
    return true;
}

bool Teleport::canUpgrade() const{
    return level < MAX_LEVEL;
}

bool Teleport::upgrade(){
    if (!canUpgrade()){
        return false;
    }
    level++;
    return true;
}

bool Teleport::use(Field& field, Robot&, Coordinates userPos, Coordinates targetPos) const{
    if (!field.posInField(targetPos) || userPos.distanceTo(targetPos) > RADIUS){
        return false;
    }
    return field.moveRobot(userPos, targetPos);
}