#include "FarStrike.h"
#include "Field.h"
#include "Robot.h"
#include "BurningStatus.h"
#include <memory>
#include <stdexcept>

int FarStrike::getDamage() const{
    return START_DAMAGE + DAMAGE_STEP*level;
}

AbilityType FarStrike::getType() const{
    return AbilityType::farStrike;
}

int FarStrike::getLevel() const{
    return level;
}

int FarStrike::getSpendEnergy() const{
    return ENERGY_SPEND;
}

bool FarStrike::needsTarget() const{
    return true;
}

bool FarStrike::movesRobot() const{
    return false;
}

bool FarStrike::canUpgrade() const{
    return level < MAX_LEVEL;
}

bool FarStrike::upgrade(){
    if (!canUpgrade()){
        return false;
    }
    level++;
    return true;
}


bool FarStrike::use(Field& field, Robot& user, Coordinates userPos, Coordinates targetPos) const{
    if (!field.posInField(targetPos) || userPos.distanceTo(targetPos) > RADIUS){
        return false;
    }
    Robot* victim = field.whoInCell(targetPos);
    if (victim == nullptr || victim->getSide() == user.getSide() || victim == &user){
        return false;
    }
    user.dealDamage(*victim, getDamage());
    victim->addStatus(std::make_unique<BurningStatus>(BURNING_TURNS));
    return true;
}