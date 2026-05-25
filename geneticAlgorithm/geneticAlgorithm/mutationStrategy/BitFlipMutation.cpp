//
// Created by Karol Laptop on 27.01.2025.
//

#include "BitFlipMutation.h"

#include <algorithm>

#include "../../individual/Individual.h"

BitFlipMutation::BitFlipMutation(int numberOfGroups, double mutationRate, MySmartPointer<int> stagnationCounter, int stagnationThreshold) :
    helperMutation(numberOfGroups, mutationRate), numberOfGroups(numberOfGroups), mutationRate(mutationRate), stagnationCounter(std::move(stagnationCounter)), stagnationThreshold(stagnationThreshold){}


void BitFlipMutation::mutate(Individual &individual, std::mt19937 &gen) {
    int numOfTargets = *stagnationCounter / stagnationThreshold;
    double rate = std::min(mutationRate * numOfTargets, 1.0);
    numOfTargets = std::min(numOfTargets, static_cast<int>(individual.getGenotype().size()));



    std::uniform_real_distribution<double> probDist(0.0, 1.0);
    if(probDist(gen) < rate) {

        if (numOfTargets > individual.getGenotype().size() / 2) {
            helperMutation.mutate(individual, gen);
        }

        std::uniform_int_distribution<int> groupDist(1, numberOfGroups);
        std::vector<int> geneIndices(individual.getGenotype().size());
        for (int i = 0; i < geneIndices.size(); ++i) {
            geneIndices[i] = i;
        }
        std::shuffle(geneIndices.begin(), geneIndices.end(), gen);

        for (int i = 0; i < numOfTargets; ++i) {
            int target = geneIndices[i];
            if (probDist(gen) < mutationRate) {
                individual.getGenotype()[target] = groupDist(gen);
            }
        }
    }
}