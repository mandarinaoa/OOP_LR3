#include "GameRunner.h"
#include "Game.h"
#include "Direction.h"
#include "AbilitySystem.h"
#include <optional>
#include <string>
#include <vector>

GameRunner::GameRunner(Game& game, InputCommand& input, ChoiceVisual& visualizer)
    :game(game), input(input), visualizer(visualizer) {}

RunnerResult GameRunner::run(){
    if (game.getStatus() == GameStatus::playing && game.getPlayer()->getCountAbility() == 0){
        chooseStartingAbility();
    }
    while (game.getStatus() == GameStatus::playing){
        chooseImprovement();
        visualizer.draw(game.getField(), game.getFogOfWar(), game.getPlayer());
        visualizer.printPlayerInfo(*game.getPlayer());
        visualizer.printDifficulty(game.getDifficulty());
        visualizer.printSettings(input.getSettings());
        std::optional<Command> command;
        do{
            command = input.readCommand();
            if (!command.has_value()){
                visualizer.printMessage("Неизвестная команда");
            }
        }while (!command.has_value());
        
        if (command.value() == Command::exitToMune){
            return RunnerResult::exitToMenu;
        }
        if (command.value() == Command::saveGame ){
            return RunnerResult::saveRequest;
        }
        if (command.value() == Command::loadGame ){
            return RunnerResult::loadRequest;
        }
        processCommand(command.value());
    }
    visualizer.draw(game.getField(), game.getFogOfWar(), game.getPlayer());
    return RunnerResult::finishLevel;
}


int GameRunner::askNumber(int minValue, int maxValue){
    std::optional<int> number = input.readNumber(minValue, maxValue);
    while (!number.has_value()){
        visualizer.printMessage("Некорреткное число");
        number = input.readNumber(minValue, maxValue);
    }
    return number.value();
}

Coordinates GameRunner::askCoordinates(){
    std::optional<Coordinates> pos = input.readCoordinates();
    while (!pos.has_value()){
        visualizer.printMessage("Введите две координаты через пробел: x y");
        pos = input.readCoordinates();
    }
    return pos.value();
}


void GameRunner::chooseStartingAbility(){
    visualizer.printMessage("Выберите начальную способность:");
    std::vector<AbilityType> types(AbilitySystem::ALL_ABILITY_TYPES.begin(), AbilitySystem::ALL_ABILITY_TYPES.end());
    visualizer.printAbilityTypes(types);
    int choice = askNumber(1, static_cast<int>(types.size()));
    game.chooseStartAbility(types[choice - 1]);
}

void GameRunner::chooseImprovement(){
    const Robot* player = game.getPlayer();
    while (player->getUpgradePoints() > 0){
        std::vector<AbilityType> newTypes;
        for (AbilityType type : AbilitySystem::ALL_ABILITY_TYPES){
            if (!player->hasAbility(type)){
                newTypes.push_back(type);
            }
        }
        std::vector<int> upgradeIndices;
        if (!game.getDifficulty().hasModifier(Modifier::noUpgrades)){
            for (int index = 0; index < player->getCountAbility(); index++){
                if (player->getAbility(index).canUpgrade()){
                    upgradeIndices.push_back(index);
                }
            }
        }
        int newCount = static_cast<int>(newTypes.size());
        int optionsCount = newCount + static_cast<int>(upgradeIndices.size());
        if (optionsCount == 0){
            return;
        }
        visualizer.printMessage("Повышение ранга! Выберите улучшение:");
        visualizer.printImprovementMenu(*player, newTypes, upgradeIndices);
        int choice = askNumber(1, optionsCount);
        if (choice <= newCount){
            game.addNewAbility(newTypes[choice - 1]);
        }else{
            game.upgradePlayerAbility(upgradeIndices[choice - newCount - 1]);
        }
    }
}

void GameRunner::useAbility(){
    if (game.abilityLimitReach()){
        visualizer.printMessage("В этом ходу способность уже использована");
        return;
    }
    const Robot* player = game.getPlayer();
    visualizer.printAbilities(*player);
    visualizer.printMessage("Номер способности (0 - отмена):");
    int choice = askNumber(0, player->getCountAbility());
    if (choice == 0){
        return;
    }
    Coordinates target(0, 0);
    if (player->getAbility(choice - 1).needsTarget()){
        visualizer.printMessage("Координаты цели (x y):");
        target = askCoordinates();
    }
    if (game.playerUseAbility(choice - 1, target)){
        visualizer.printMessage("Способность применена");
    }else{
        visualizer.printMessage("Способность не сработала");
    }
}

void GameRunner::processCommand(Command command){
    switch(command){
        case Command::up:
            visualizer.printActionResult(game.playerMove(Direction::up));
            break;
        case Command::down:
            visualizer.printActionResult(game.playerMove(Direction::down));
            break;
        case Command::left:
            visualizer.printActionResult(game.playerMove(Direction::left));
            break;
        case Command::right:
            visualizer.printActionResult(game.playerMove(Direction::right));
            break;
        case Command::skipTurn:
            game.skipTurn();
            break;
        case Command::useAbility:
            useAbility();
            break;
        case Command::switchDisplay:
            visualizer.nextMode();
            break;
        default:
            break;
    }
}
