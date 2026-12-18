#pragma once
#include <random>
#include <vector>

class Randomizer{
    std::mt19937 generator;
public:
    Randomizer(unsigned int seed = std::random_device{}());
    int randInt(int minValue, int maxValue);
    int chooseByProbability(const std::vector<int>& weights);
};