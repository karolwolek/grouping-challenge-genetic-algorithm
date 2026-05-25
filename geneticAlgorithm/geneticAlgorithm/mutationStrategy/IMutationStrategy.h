//
// Created by Karol Laptop on 21.01.2025.
//

#ifndef IMUTATIONSTRATEGY_H
#define IMUTATIONSTRATEGY_H

class Individual;

class IMutationStrategy {
public:
    virtual ~IMutationStrategy() = default;
    virtual void mutate(Individual &individual, std::mt19937 &gen) = 0;

};

#endif //IMUTATIONSTRATEGY_H
