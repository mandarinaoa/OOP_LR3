#include "FactorySystem.h"
#include "Field.h"
#include "Robot.h"
#include <algorithm>
#include <stdexcept>

bool FactorySystem::cellIsFree(const Field& field, Coordinates pos) const{
    return field.posInField(pos) && field.posIsPassable(pos) && field.whoInCell(pos) == nullptr;
}

void FactorySystem::addFactory(Field& field, Coordinates pos, int spawnInterval, int enemyRank, int turnsLeft){
    RobotFactory factory(pos, spawnInterval, enemyRank, turnsLeft);
    for (Coordinates cell : factory.occupiedCells()){
        if (!cellIsFree(field, cell)){
            throw std::invalid_argument("Завод не помещается в этом месте");
        }
    }
    for (Coordinates cell : factory.occupiedCells()){
        field.changeCellType(cell, CellType::factory);
    }
    factories.push_back(factory);
}

std::vector<std::pair<Coordinates, std::unique_ptr<Robot>>> FactorySystem::spawnEnemies(const Field& field){
    std::vector<std::pair<Coordinates, std::unique_ptr<Robot>>> spawned;
    for (RobotFactory& factory: factories){
        if (!factory.tick()){
            continue;;
        }
        for (Coordinates cell : factory.neighborCells()){
            bool alreadyChosen = std::any_of(spawned.begin(), spawned.end(), [&cell](const auto& item){return item.first == cell; });
            if (!alreadyChosen && cellIsFree(field, cell)){
                spawned.emplace_back(cell, factory.createEnemy());
                break;
            }
        }
    }
    return spawned;
}


const std::vector<RobotFactory>& FactorySystem::getFactories() const{
    return factories;
}
