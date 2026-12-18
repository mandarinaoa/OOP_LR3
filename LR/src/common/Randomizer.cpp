#include "Randomizer.h"
#include <stdexcept>

Randomizer::Randomizer(unsigned int seed):generator(seed){}

int Randomizer::randInt(int minValue, int maxValue){
    if (minValue > maxValue){
        throw std::invalid_argument("Неверный диапазон");
    }
    std::uniform_int_distribution<int> distribution (minValue, maxValue);
    return distribution(generator);
}

int Randomizer::chooseByProbability(const std::vector<int>& weights){
    if (weights.empty()){
        throw std::invalid_argument("Вектор весов не может быть пустым");
    }
    bool hasPositiveWeight = false;

    for (int weight : weights){
        if (weight < 0){
            throw std::invalid_argument("Вес не должен быть отрицательным");
        }
        if (weight > 0){
            hasPositiveWeight = true;
        }
    }
    if (!hasPositiveWeight){
        throw std::invalid_argument("Хотя бы один вес должен быть положительным");
    }
    std::discrete_distribution<int> distribution(weights.begin(), weights.end());
    return distribution(generator);
}