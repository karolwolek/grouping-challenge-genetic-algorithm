//
// Created by Karol Laptop on 27.01.2025.
//

#include "UniformCrossover.h"

#include "../../individual/Individual.h"

UniformCrossover::UniformCrossover(const double bias) : bias(bias) {}

std::vector<Individual> UniformCrossover::crossover(const Individual &parent1, const Individual &parent2, std::mt19937 &gen) {
    const std::vector<int> &genotype1 = parent1.getGenotype();
    const std::vector<int> &genotype2 = parent2.getGenotype();

    std::uniform_real_distribution<> dis(0.0, 1.0);

    std::vector<int> offspringGenotype1;
    std::vector<int> offspringGenotype2;
    offspringGenotype1.reserve(genotype1.size());
    offspringGenotype2.reserve(genotype1.size());

    for(int i = 0; i < genotype1.size(); i++) {
        if((dis)(gen) < bias) {
            offspringGenotype1.push_back(genotype1[i]);
            offspringGenotype2.push_back(genotype2[i]);
        } else {
            offspringGenotype2.push_back(genotype1[i]);
            offspringGenotype1.push_back(genotype2[i]);
        }
    }

    Individual offspring1(std::move(offspringGenotype1));
    Individual offspring2(std::move(offspringGenotype2));

    return {std::move(offspring1), std::move(offspring2)};
}


