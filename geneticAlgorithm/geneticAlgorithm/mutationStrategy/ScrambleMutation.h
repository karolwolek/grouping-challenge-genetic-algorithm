//
// Created by Karol Laptop on 27.01.2025.
//

#ifndef SCRAMBLEMUTATION_H
#define SCRAMBLEMUTATION_H
#include <random>

#include "IMutationStrategy.h"


class Individual;

class ScrambleMutation : public IMutationStrategy{
public:
    ScrambleMutation(int numberOfGroups, double mutationRate);

    void mutate(Individual &individual, std::mt19937 &gen) override;

private:
    int numberOfGroups;
    double mutationRate;
};



#endif //SCRAMBLEMUTATION_H
