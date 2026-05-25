//
// Created by Karol Laptop on 27.01.2025.
//

#include "TournamentSelection.h"
#include "../../individual/Individual.h"

TournamentSelection::TournamentSelection(int tournamentSize_) : tournamentSize(tournamentSize_) {}


const Individual& TournamentSelection::select(const std::vector<Individual> &population, const std::vector<double> &fitnesses, std::mt19937 &gen) {
    std::uniform_int_distribution<> dis(0, static_cast<int>(population.size()) - 1);
    double bestFitness = -std::numeric_limits<double>::infinity();
    int bestIdx = -1;

    for (int i = 0; i < tournamentSize; ++i) {
        int idx = dis(gen);
        if (fitnesses[idx] > bestFitness) {
            bestFitness = fitnesses[idx];
            bestIdx = idx;
        }
    }

    return population[bestIdx];
}

