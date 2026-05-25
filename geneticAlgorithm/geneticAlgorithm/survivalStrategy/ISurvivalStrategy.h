//
// Created by Karol Laptop on 21.01.2025.
//

#ifndef ISURVIVALSTRATEGY_H
#define ISURVIVALSTRATEGY_H

class Individual;

class ISurvivalStrategy {
public:
    virtual ~ISurvivalStrategy() = default;

    virtual std::vector<Individual> selectSurvivors(const std::vector<Individual> &currentPopulation,
                                                    const std::vector<double> &currentFitnesses,
                                                    const std::vector<Individual> &offspring,
                                                    const std::vector<double> &offspringFitnesses,
                                                    std::mt19937 &gen) = 0;

};

#endif //ISURVIVALSTRATEGY_H
