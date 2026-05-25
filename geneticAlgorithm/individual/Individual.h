//
// Created by Karol Laptop on 21.01.2025.
//

#ifndef INDIVIDUAL_H
#define INDIVIDUAL_H


#include <random>
#include <vector>
#include "../myGroupingEvaluator/MyCachedEvaluator.h"
#include "../geneticAlgorithm/mutationStrategy/IMutationStrategy.h"

class IMutationStrategy;
class ICrossoverStrategy;

class Individual {
public:
    // Individual() = default;
    explicit Individual(std::vector<int> &&genotype);
    Individual(const Individual& other);
    Individual(Individual&& other) noexcept;
    ~Individual();

    Individual& operator=(const Individual& other);
    Individual& operator=(Individual &&other) noexcept;

    const std::vector<int>& getGenotype() const { return genotype; }
    std::vector<int>& getGenotype() { return genotype; }
    double getSumOfDistances() const { return sumOfDistances; }
    double getFitness() const { return (sumOfDistances > 0) ? (1 / sumOfDistances) : 0.0; }
    // double getNormalizedDiversity() const { return normalizedDiversity; }
    // double getNormalizedFitness() const { return normalizedFitness; }
    const NGroupingChallenge::CPoint& getGroupingCentroid() const { return groupingCentroid; }
    NGroupingChallenge::CPoint& getGroupingCentroid() { return groupingCentroid; }

    void setSumOfDistances(const double sumOfDistances) { this->sumOfDistances = sumOfDistances; }
    void setDiversity(const double diversity) { this->diversity = diversity; }

    double normalizeFitness(const double minDistance, const double maxDistance);
    double normalizeDiversity(const double minDiversity, const double maxDiversity);
    double evaluateDistance(MyCachedEvaluator &evaluator);
    void mutate(MySmartPointer<IMutationStrategy>& mutationStrategy, std::mt19937 &gen);

    bool operator==(const Individual& other) const;

private:
    const int WRONG_VALUE = -1;
    std::vector<int> genotype;
    double sumOfDistances = WRONG_VALUE;
    double diversity = WRONG_VALUE;
    NGroupingChallenge::CPoint groupingCentroid;
};

#endif

