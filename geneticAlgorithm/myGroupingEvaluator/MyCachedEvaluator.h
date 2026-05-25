//
// Created by Karol Laptop on 22.01.2025.
//

#ifndef MYCACHEDEVALUATOR_H
#define MYCACHEDEVALUATOR_H
#include <future>

#include "../../threadPool/ThreadPool.h"
#include "../soaPoint/SoAPoints.h"
#include "groupingEvaluator/GroupingEvaluator.h"


class Individual;

class MyCachedEvaluator{
public:
    MyCachedEvaluator(
        const NGroupingChallenge::CGroupingEvaluator &groupingEvaluator,
        const MySmartPointer<ThreadPool> &pThreadPool
        );
    MyCachedEvaluator(const MyCachedEvaluator &other) = delete;
    MyCachedEvaluator(MyCachedEvaluator &&other) noexcept;

    ~MyCachedEvaluator() = default;

    MyCachedEvaluator& operator=(const MyCachedEvaluator &other) = delete;
    MyCachedEvaluator& operator=(MyCachedEvaluator &&other) noexcept;

    double updateDistanceAndCentroid(Individual &individual);
    void updateDistanceAndCentroid(std::vector<Individual> &population);
    void updateDiversity(std::vector<Individual> &population);

    std::vector<double> computeNormalizedFitness(std::vector<Individual> &population) const;
    std::vector<double> computeNormalizedDiversity(std::vector<Individual> &population) const;

    int getNumberOfPoints() const { return points.numberOfPoints(); }
    int getNumberOfDimensions() const { return points.numberOfDimensions(); }
    int getUpperGroupBound() const { return upperGroupBound; }
    int getLowerGroupBound() const { return lowerGroupBound; }
    int getNumberOfGroups() const { return upperGroupBound - lowerGroupBound + 1; };

    double getMinDistance() const { return currentMinDistance; }
    double getMaxDistance() const { return currentMaxDistance; }
    double getMinDiversity() const { return currentMinDiversity; }
    double getMaxDiversity() const { return currentMaxDiversity; }

    void resetDistanceBounds();
    void resetDiversityBounds();

    void updateGlobalDistanceBounds(double result);
    void updateGlobalDistanceBounds(double min, double max);
    void updateGlobalDiversityBounds(double diversity);


private:
    static bool shouldReturnCachedDistance(const Individual &individual) ;
    std::vector<std::future<std::pair<double, std::vector<double>>>> computeSquaredDistanceSums(Individual &individual);
    double aggregateDistanceResults(Individual &individual,std::vector<std::future<std::pair<double, std::vector<double>>>> &futures) const;

    std::future<std::pair<double, std::vector<double>>> evaluateSingleDimension(const vector<int> &solution, int dimension);

    const double WRONG_VALUE = -1;

    int upperGroupBound;
    int lowerGroupBound;

    SoAPoints points;
    MySmartPointer<ThreadPool> pThreadPool;

    double currentMinDistance = WRONG_VALUE;
    double currentMaxDistance = WRONG_VALUE;
    double currentMinDiversity = WRONG_VALUE;
    double currentMaxDiversity = WRONG_VALUE;
};

#endif //MYCACHEDEVALUATOR_H




