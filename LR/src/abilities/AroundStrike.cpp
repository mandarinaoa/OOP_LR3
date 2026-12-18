#include "AroundStrike.h"
#include "Field.h"
#include "Robot.h"
#include "OverloadStatus.h"
#include <memory>
#include <stdexcept>

int AroundStrike::getRadius() const {
    return START_RADIUS + level;
}

AbilityType AroundStrike::getType() const{
    return AbilityType::aroundStrike;
}

int AroundStrike::getLevel() const{
    return level;
}

int AroundStrike::getSpendEnergy() const{
    return ENERGY_SPEND;
}

bool AroundStrike::needsTarget() const{
    return false;
}

bool AroundStrike::movesRobot() const{
    return false;
}

bool AroundStrike::canUpgrade() const{
    return level < MAX_LEVEL;
}

bool AroundStrike::upgrade(){
    if (!canUpgrade()){
        return false;
    }
    level++;
    return true;
}

bool AroundStrike::use(Field& field, Robot& user, Coordinates userPos, Coordinates) const{
    int radius = getRadius();
    for (int y = userPos.getY() - radius; y <= userPos.getY() + radius; y++){
        for (int x = userPos.getX() - radius; x <= userPos.getX() + radius; x++){
            Coordinates pos(x, y);
            if (!field.posInField(pos)){
                continue;
            }
            Robot* victim = field.whoInCell(pos);
            if(victim != nullptr && victim->getSide()!=user.getSide() && victim != &user){
                user.dealDamage(*victim, DAMAGE);
                victim->addStatus(std::make_unique<OverloadStatus>());
            }
        }
    }
    return true;
}