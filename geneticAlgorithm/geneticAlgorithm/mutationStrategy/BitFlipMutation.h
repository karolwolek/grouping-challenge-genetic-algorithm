//
// Created by Karol Laptop on 27.01.2025.
//

#ifndef BITFLIPMUTATION_H
#define BITFLIPMUTATION_H
#include <random>

#include "IMutationStrategy.h"
#include "ScrambleMutation.h"
#include "../../../mySmartPointer/MySmartPointer.h"


class Individual;

class BitFlipMutation : public IMutationStrategy {
public:
    BitFlipMutation(int numberOfGroups, double mutationRate, MySmartPointer<int> stagnationCounter, int stagnationThreshold = 10);

    void mutate(Individual &individual, std::mt19937 &gen) override;
private:
    ScrambleMutation helperMutation;

    int numberOfGroups;
    double mutationRate;
    MySmartPointer<int> stagnationCounter;
    int stagnationThreshold;
};



#endif //BITFLIPMUTATION_H
