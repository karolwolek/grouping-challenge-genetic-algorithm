//
// Created by Karol Laptop on 21.01.2025.
//

#ifndef ISELECTIONSTRATEGY_H
#define ISELECTIONSTRATEGY_H

class Individual;

class ISelectionStrategy {
public:
    virtual ~ISelectionStrategy() = default;
    virtual const Individual& select(const std::vector<Individual> &population, const std::vector<double> &fitnesses, std::mt19937 &gen) = 0;
};

#endif //ISELECTIONSTRATEGY_H
