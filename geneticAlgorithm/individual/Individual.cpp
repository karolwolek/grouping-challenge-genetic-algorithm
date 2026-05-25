//
// Created by Karol Laptop on 21.01.2025.
//

#include "Individual.h"

#include <utility>


Individual::Individual(std::vector<int> &&genotype) :
    genotype(std::move(genotype)) {}

Individual::~Individual() = default;

Individual::Individual(const Individual &other) :
    genotype(other.genotype), sumOfDistances(other.sumOfDistances){}

Individual::Individual(Individual &&other) noexcept :
    genotype(std::move(other.genotype)), sumOfDistances(other.sumOfDistances){}

Individual &Individual::operator=(const Individual &other) {
    if(&other != this) {
        genotype = other.genotype;
        sumOfDistances = other.sumOfDistances;
    }
    return *this;
}

Individual &Individual::operator=(Individual &&other) noexcept {
    if(&other != this) {
        genotype = std::move(other.genotype);
        sumOfDistances = other.sumOfDistances;
    }
    return *this;
}

double Individual::normalizeDiversity(const double minDiversity, const double maxDiversity) {
    if(diversity == -1) {
        return 0.0;
    }
    double denominator = maxDiversity - minDiversity;
    if(denominator == 0.0) {
        return 0.5;
    }
    double normalizedDiversity = (diversity - minDiversity) / denominator;
    return normalizedDiversity;
}

double Individual::normalizeFitness(const double minDistance, const double maxDistance) {
    if(sumOfDistances == -1) {
        return 0.0;
    }
    double denominator = maxDistance - minDistance;
    if(denominator == 0.0) {
        return 0.5;
    }
    double normalizedFitness = (maxDistance - sumOfDistances) / denominator;
    return normalizedFitness;
}

bool Individual::operator==(const Individual &other) const {
    return sumOfDistances == other.sumOfDistances;
}

double Individual::evaluateDistance(MyCachedEvaluator &evaluator) {
    return evaluator.updateDistanceAndCentroid(*this);
}

void Individual::mutate(MySmartPointer<IMutationStrategy>& mutationStrategy, std::mt19937 &gen) {
    mutationStrategy->mutate(*this, gen);
}











