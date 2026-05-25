//
// Created by Karol Laptop on 21.01.2025.
//

#ifndef ICROSSOVERSTRATEGY_H
#define ICROSSOVERSTRATEGY_H

class Individual;

class ICrossoverStrategy {
public:
    virtual ~ICrossoverStrategy() = default;
    virtual std::vector<Individual> crossover(const Individual &parent1, const Individual &parent2, std::mt19937 &gen) = 0;
};

#endif //ICROSSOVERSTRATEGY_H
