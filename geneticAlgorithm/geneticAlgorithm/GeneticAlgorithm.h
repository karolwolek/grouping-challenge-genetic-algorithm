//
// Created by Karol Laptop on 21.01.2025.
//

#ifndef GENETICALGORITHM_H
#define GENETICALGORITHM_H

#include <random>

#include "../individual/Individual.h"
#include "../myGroupingEvaluator/MyCachedEvaluator.h"
#include "../mySmartPointer/MySmartPointer.h"
#include "crossoverStrategy/ICrossoverStrategy.h"
#include "mutationStrategy/IMutationStrategy.h"
#include "selectionStrategy/ISelectionStrategy.h"
#include "survivalStrategy/ISurvivalStrategy.h"


class Individual;
class ThreadPool;

class GeneticAlgorithm {
public:
    GeneticAlgorithm(
    const NGroupingChallenge::CGroupingEvaluator &groupingEvaluator,
    int populationSize,
    double mutationRate,
    double fitnessWeight,
    int tournamentSize,
    double eliteRate,
    double crossoverBias,
    const MySmartPointer<ThreadPool>& threadPool
    );

    GeneticAlgorithm(
        const NGroupingChallenge::CGroupingEvaluator &groupingEvaluator,
        int populationSize,
        double mutationRate,
        double fitnessWeight,
        MySmartPointer<ISelectionStrategy> selectionStrategy,
        MySmartPointer<ICrossoverStrategy> crossoverStrategy,
        MySmartPointer<IMutationStrategy> mutationStrategy,
        MySmartPointer<ISurvivalStrategy> survivalStrategy,
        MySmartPointer<ThreadPool> threadPool
    );

    void run();
    Individual& retrieveBestIndividual();

private:

    // GA Parameters
    int populationSize;
    double mutationRate;
    double wf;

    // Components
    MySmartPointer<ThreadPool> threadPool;
    MyCachedEvaluator evaluator;
    MySmartPointer<int> stagnationCounter;

    // Population
    std::vector<Individual> population;
    Individual currentBestIndividual;

    // Strategies
    MySmartPointer<ISelectionStrategy> selectionStrategy;
    MySmartPointer<ICrossoverStrategy> crossoverStrategy;
    MySmartPointer<IMutationStrategy> mutationStrategy;
    MySmartPointer<ISurvivalStrategy> survivalStrategy;

    // Random Number Generator
    std::mt19937 gen;

    // GA Methods
    void initializePopulation();
    std::vector<Individual> generateOffspring(const std::vector<double> &compositeFitness);
    void evaluatePopulation(std::vector<double> &fitness, std::vector<double> &diversity);
    void evaluatePopulation(std::vector<Individual> &population, std::vector<double> &fitness, std::vector<double> &diversity);
    void resetEvaluatorBounds();
    Individual findBestIndividual(const std::vector<double> &fitnesses) const;
    double calculateCompositeFitness(double fitness, double diversity) const;
    std::vector<double> calculateCompositeFitness(const std::vector<double> &fitness, const std::vector<double> &diversity) const;
};



#endif //GENETICALGORITHM_H
