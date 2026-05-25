//
// Created by Karol Laptop on 27.01.2025.
//

#ifndef TOURNAMENTSELECTION_H
#define TOURNAMENTSELECTION_H

#include <random>
#include <vector>

#include "ISelectionStrategy.h"


class Individual;

class TournamentSelection : public ISelectionStrategy {
public:
    explicit TournamentSelection(int tournamentSize_);
    ~TournamentSelection() override = default;

    const Individual& select(const std::vector<Individual> &population, const std::vector<double> &fitnesses, std::mt19937 &gen) override;

private:
    int tournamentSize;
};



#endif //TOURNAMENTSELECTION_H
