//
// Created by Karol Laptop on 27.01.2025.
//

#include "ElitismSurvival.h"

#include <algorithm>

#include "../../individual/Individual.h"

ElitismSurvival::ElitismSurvival(double eliteRate) : eliteRate(eliteRate) {}

std::vector<Individual> ElitismSurvival::selectSurvivors(const std::vector<Individual> &currentPopulation, const std::vector<double> &currentFitnesses, const std::vector<Individual> &offspring, const std::vector<double> &offspringFitnesses, std::mt19937 &gen) {
    std::vector<Individual> survivors;
    survivors.reserve(currentPopulation.size());
    std::vector<std::pair<Individual, double>> allIndividuals;
    allIndividuals.reserve(currentPopulation.size() + offspring.size());

    for(int i = 0; i < currentPopulation.size(); i++) {
        allIndividuals.emplace_back(currentPopulation[i], currentFitnesses[i]);
    }

    for(int i = 0; i < offspring.size(); i++) {
        allIndividuals.emplace_back(offspring[i], offspringFitnesses[i]);
    }

    std::sort(allIndividuals.begin(), allIndividuals.end(), [](const std::pair<Individual, double> &a, const std::pair<Individual, double> &b) {
        return a.second > b.second;
    });

    const int eliteSize = eliteRate * static_cast<int>(currentPopulation.size());
    for(int i = 0; i < eliteSize; i++) {
        survivors.emplace_back(allIndividuals[i].first);
    }
    std::uniform_int_distribution<int> dist(0, offspring.size() - 1);
    for(int i = eliteSize; i < currentPopulation.size(); i++) {
        survivors.push_back(offspring[dist(gen)]);
    }

    return survivors;
}


