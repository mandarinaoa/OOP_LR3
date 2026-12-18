#include "EnemyAi.h"
#include "AbilitySystem.h"
#include "Field.h"
#include "Robot.h"
#include <optional>

EnemyAi::EnemyAi(Randomizer& randomizer)
    :randomizer(randomizer){}

Direction EnemyAi::chooseDirection(){
    int directionIndex = randomizer.randInt(0, static_cast<int>(DIRECTIONS.size()) - 1);
    return DIRECTIONS[directionIndex];
}

void EnemyAi::useAbilities(Field& field, Robot& robot, AbilitySystem& abilitySystem){
    for (int index = 0; index < robot.getCountAbility(); index++){
        AbilityType type = robot.getAbility(index).getType();
        if (type == AbilityType::heal && robot.getHealth()*2 < robot.getMaxHealth()){
            abilitySystem.useAbility(field, robot, index, Coordinates(0, 0));
        }else if (type == AbilityType::teleport && randomizer.randInt(1, 100) <= TELEPORT_CHANCE){
            std::optional<Coordinates> pos = field.posRobot(&robot);
            if (pos.has_value()){
                int targetX = pos.value().getX() + randomizer.randInt(-TELEPORT_RADIUS, TELEPORT_RADIUS);
                int targetY = pos.value().getY() + randomizer.randInt(-TELEPORT_RADIUS, TELEPORT_RADIUS);
                abilitySystem.useAbility(field, robot, index, Coordinates(targetX, targetY));
            }
        }
    }
}