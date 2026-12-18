#include "DifficultySettings.h"
#include <stdexcept>

DifficultySettings::DifficultySettings(Difficulty difficulty, Randomizer& randomizer)
    :difficulty(difficulty){
    std::vector<Modifier> available = {Modifier::oneAbilityInTurn, Modifier::randomStatusEachTurn,
        Modifier::keepStatuses, Modifier::noUpgrades};
    int count = enemyRankBonus();
    for (int i = 0; i < count; i++){
        int index = randomizer.randInt(0, static_cast<int>(available.size()) - 1);
        modifiers.push_back(available[index]);
        available.erase(available.begin() + index);
    }
}

DifficultySettings::DifficultySettings(Difficulty difficulty, const std::vector<Modifier>& modifiers)
    :difficulty(difficulty){
    enemyRankBonus();
    for (Modifier modifier : modifiers){
        if (modifier < Modifier::oneAbilityInTurn || modifier > Modifier::noUpgrades){
            throw std::invalid_argument("Некорректный модификатор");
        }
        if (hasModifier(modifier)){
            throw std::invalid_argument("Модификаторы не должны повторяться");
        }
        this->modifiers.push_back(modifier);
    }
    if (static_cast<int>(this->modifiers.size()) != enemyRankBonus()){
        throw std::invalid_argument("Некорректное количество модификаторов");
    }
}

Difficulty DifficultySettings::getDifficulty() const{
    return difficulty;
}

const std::vector<Modifier>& DifficultySettings::getModifiers() const{
    return modifiers;
}

bool DifficultySettings::hasModifier(Modifier modifier) const{
    for (Modifier current : modifiers){
        if (current == modifier){
            return true;
        }
    }
    return false;
}

int DifficultySettings::enemyRankBonus() const{
    switch (difficulty){
        case Difficulty::easy:
            return 0;
        case Difficulty::normal:
            return 1;
        case Difficulty::hard:
            return 2;
    }
    throw std::invalid_argument("Неизвестная сложность");
}
