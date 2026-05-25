//
// Created by Karol Laptop on 27.01.2025.
//

#ifndef ELITISMSURVIVAL_H
#define ELITISMSURVIVAL_H
#include <random>

#include "ISurvivalStrategy.h"


class Individual;

class ElitismSurvival : public ISurvivalStrategy {
public:
    explicit ElitismSurvival(double eliteRate = 0.05);

    std::vector<Individual> selectSurvivors(
        const std::vector<Individual> &currentPopulation,
        const std::vector<double> &currentFitnesses,
        const std::vector<Individual> &offspring,
        const std::vector<double> &offspringFitnesses,
        std::mt19937 &gen) override;

private:
    double eliteRate;
};



#endif //ELITISMSURVIVAL_H
