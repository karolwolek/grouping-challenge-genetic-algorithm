//
// Created by Karol Laptop on 27.01.2025.
//

#ifndef UNIFORMCROSSOVER_H
#define UNIFORMCROSSOVER_H
#include <random>

#include "ICrossoverStrategy.h"

class Individual;

class UniformCrossover final : public ICrossoverStrategy {
public:
    explicit UniformCrossover(double bias = 0.5);
    std::vector<Individual> crossover(const Individual &parent1, const Individual &parent2, std::mt19937 &gen) override;
private:
    double bias;

};



#endif //UNIFORMCROSSOVER_H
