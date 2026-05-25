//
// Created by Karol Laptop on 22.01.2025.
//

#include "MyCachedEvaluator.h"

#include <numeric>

#include "../individual/Individual.h"



MyCachedEvaluator::MyCachedEvaluator(
    const NGroupingChallenge::CGroupingEvaluator &groupingEvaluator,
    const MySmartPointer<ThreadPool> &pThreadPool
) :
    upperGroupBound(groupingEvaluator.iGetUpperBound()),
    lowerGroupBound(groupingEvaluator.iGetLowerBound()),
    pThreadPool(pThreadPool)
{
    if(points.initialize(groupingEvaluator.vGetPoints()) == false) {
        throw std::invalid_argument("NO POINTS PROVIDED");
    };
}

MyCachedEvaluator::MyCachedEvaluator(MyCachedEvaluator &&other) noexcept :
    upperGroupBound(other.upperGroupBound),
    lowerGroupBound(other.lowerGroupBound),
    points(std::move(other.points)),
    pThreadPool(std::move(other.pThreadPool)),
    currentMaxDistance(other.currentMaxDistance),
    currentMinDistance(other.currentMinDistance),
    currentMaxDiversity(other.currentMaxDiversity),
    currentMinDiversity(other.currentMinDiversity)
{
}

MyCachedEvaluator &MyCachedEvaluator::operator=(MyCachedEvaluator &&other) noexcept {
    if(&other != this) {
        upperGroupBound = other.upperGroupBound;
        lowerGroupBound = other.lowerGroupBound;
        points = std::move(other.points);
        pThreadPool = std::move(other.pThreadPool);
        currentMaxDistance = other.currentMaxDistance;
        currentMinDistance = other.currentMinDistance;
        currentMaxDiversity = other.currentMaxDiversity;
        currentMinDiversity = other.currentMinDiversity;
    }
    return *this;
}

void MyCachedEvaluator::updateDistanceAndCentroid(std::vector<Individual> &population) {
    for(Individual &individual : population) {
        updateGlobalDistanceBounds(updateDistanceAndCentroid(individual));
    }
}

double MyCachedEvaluator::updateDistanceAndCentroid(Individual &individual) {
    if (shouldReturnCachedDistance(individual)) {
        return individual.getSumOfDistances();
    }

    if (points.numberOfPoints() == 0) {
        return -1;
    }

    auto futureSqDistSumsWithCentroidsPerDim = computeSquaredDistanceSums(individual);
    double result = aggregateDistanceResults(individual, futureSqDistSumsWithCentroidsPerDim);

    return result;
}


bool MyCachedEvaluator::shouldReturnCachedDistance(const Individual &individual) {
    return individual.getSumOfDistances() > 0;
}

std::vector<std::future<std::pair<double, std::vector<double>>>> MyCachedEvaluator::computeSquaredDistanceSums(Individual &individual) {
    std::vector<std::future<std::pair<double, std::vector<double>>>> futures;
    futures.reserve(points.numberOfDimensions());

    for (int i = 0; i < points.numberOfDimensions(); i++) {
        futures.push_back(evaluateSingleDimension(individual.getGenotype(), i));
    }

    return futures;
}

double MyCachedEvaluator::aggregateDistanceResults(Individual &individual, std::vector<std::future<std::pair<double, std::vector<double>>>> &futures) const {
    double result = 0.0;

    for (int i = 0; i < points.numberOfDimensions(); i++) {
        std::pair<double, std::vector<double>> sqDistSumWithCentroidsPerDim = futures[i].get();
        result += sqDistSumWithCentroidsPerDim.first;

        // calculating grouping centroid
        double groupingCentroidCoord = std::accumulate(
            sqDistSumWithCentroidsPerDim.second.begin(),
            sqDistSumWithCentroidsPerDim.second.end(), 0.0,
            [](const double &sum, const double val) {
                return std::isnan(val) ? sum : sum + val;
            });
        individual.getGroupingCentroid().vAddCoordinate(groupingCentroidCoord / getNumberOfGroups());
    }

    result = sqrt(result);
    individual.setSumOfDistances(result);

    return result;
}

void MyCachedEvaluator::updateGlobalDistanceBounds(const double result) {
    if(result < currentMinDistance || currentMinDistance == WRONG_VALUE) {
        currentMinDistance = result;
    }
    if(result > currentMaxDistance) {
        currentMaxDistance = result;
    }
}

void MyCachedEvaluator::updateGlobalDistanceBounds(const double min, const double max) {
    if(min < currentMinDistance || currentMinDistance == WRONG_VALUE) {
        currentMinDistance = min;
    }
    if(max > currentMaxDistance) {
        currentMaxDistance = max;
    }
}

void MyCachedEvaluator::updateGlobalDiversityBounds(const double diversity) {
    if(diversity < currentMinDiversity || currentMinDiversity == WRONG_VALUE) {
        currentMinDiversity = diversity;
    }
    if(diversity > currentMaxDiversity) {
        currentMaxDiversity = diversity;
    }
}


future<pair<double, std::vector<double>>> MyCachedEvaluator::evaluateSingleDimension(const vector<int> &solution, int dimension) {
    return pThreadPool->enqueue([this, &solution, dimension]() {

        double squaredResult = 0.0;
        std::vector<double> centroids(getNumberOfGroups(), 0.0);
        int groupCardinality[getNumberOfGroups()] = {};

        // CENTROID CALCULATION
        int point = 0;
        for (const int group : solution) {
            const int index = group - 1;

            groupCardinality[index]++;
            const int n = groupCardinality[index];

            if (n == 1) {
                centroids[index] = points(point, dimension);
            } else {
                double a = 1.0 / n;
                double b = 1.0 - a;

                centroids[index] = (a * points(point, dimension)) + (b * centroids[index]);
            }
            point++;
        }

        // SQUARED DISTANCE CALCULATION
        point = 0;
        for(const int group : solution) {
            squaredResult += (centroids[group - 1] - points(point, dimension)) * (centroids[group - 1] - points(point, dimension));
            point++;
        }
        return std::make_pair(squaredResult, std::move(centroids));
    });
}

void MyCachedEvaluator::updateDiversity(std::vector<Individual> &population) {
    double populationCentroidCoords[points.numberOfDimensions()] = {};
    int nComputations = 0;
    for(Individual &individual : population) {
        // on the fly average
        nComputations++;
        double a = 1.0 / nComputations;
        double b = 1.0 - a;

        if(individual.getGroupingCentroid().vGetCoordinates().empty()) {
            return;
        }
        int index = 0;
        for(const double coordinate : individual.getGroupingCentroid().vGetCoordinates()) {
            populationCentroidCoords[index] = (a * coordinate) + (b * populationCentroidCoords[index]);
            index++;
        }
    }
    NGroupingChallenge::CPoint populationCentroid;
    for(int i = 0; i < points.numberOfDimensions(); i++) {
        populationCentroid.vAddCoordinate(populationCentroidCoords[i]);
    }
    for(Individual &individual : population) {
        double diversity = populationCentroid.dCalculateDistance(individual.getGroupingCentroid());
        updateGlobalDiversityBounds(diversity);
        individual.setDiversity(diversity);
    }
}

void MyCachedEvaluator::resetDistanceBounds() {
    currentMaxDistance = WRONG_VALUE;
    currentMinDistance = WRONG_VALUE;
}

void MyCachedEvaluator::resetDiversityBounds() {
    currentMaxDiversity = WRONG_VALUE;
    currentMinDiversity = WRONG_VALUE;
}

std::vector<double> MyCachedEvaluator::computeNormalizedFitness(std::vector<Individual> &population) const {
    std::vector<double> fitness;
    fitness.reserve(population.size());
    for(Individual &individual : population) {
        fitness.emplace_back(individual.normalizeFitness(currentMinDistance, currentMaxDistance));
    }
    return fitness;
}

std::vector<double> MyCachedEvaluator::computeNormalizedDiversity(std::vector<Individual> &population) const {
    std::vector<double> diversity;
    diversity.reserve(population.size());
    for(Individual &individual : population) {
        diversity.emplace_back(individual.normalizeDiversity(currentMinDiversity, currentMaxDiversity));
    }
    return diversity;
}






// double MyCachedEvaluator::evaluate(Individual &individual) {
//     if(individual.getSumOfDistances() > 0) {
//         return individual.getSumOfDistances();
//     }
//
//     if(points.numberOfPoints() == 0) {
//         return -1;
//     }
//
//     std::vector<std::future<std::pair<double, std::vector<double>>>> futureSqDistSumsWithCentroidsPerDim;
//
//     futureSqDistSumsWithCentroidsPerDim.reserve(points.numberOfDimensions());
//     for(int i = 0; i < points.numberOfDimensions(); i++) {
//         // ======================================================================================
//         // ==== REMEMBER THAT PARALLELIZATION CATCHES GENOTYPE BY REFERENCE =====================
//         // ======================================================================================
//         futureSqDistSumsWithCentroidsPerDim.push_back(evaluateSingleDimension(individual.getGenotype(), i));
//         // ======================================================================================
//     }
//
//     double result = 0.0;
//     for(int i = 0; i < points.numberOfDimensions(); i++) {
//         std::pair<double, std::vector<double>> sqDistSumWithCentroidsPerDim = futureSqDistSumsWithCentroidsPerDim[i].get();
//         result += sqDistSumWithCentroidsPerDim.first;
//
//         double groupingCentroidCoord = 0.0;
//         for(int j = 0; j < numberOfGroups; j++) {
//             groupingCentroidCoord += sqDistSumWithCentroidsPerDim.second[j];
//         }
//         individual.getGroupingCentroid().vAddCoordinate(groupingCentroidCoord / numberOfGroups);
//     }
//
//     result = sqrt(result);
//     individual.setSumOfDistances(result);
//
//     if(currentMinDistance == WRONG_VALUE || result < currentMinDistance) {
//         currentMinDistance = result;
//     }
//     if(result > currentMaxDistance) {
//         currentMaxDistance = result;
//     }
//     return result;
// }






