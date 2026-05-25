//
// Created by Karol Laptop on 21.01.2025.
//

#include "GeneticAlgorithm.h"

#include "crossoverStrategy/UniformCrossover.h"
#include "mutationStrategy/BitFlipMutation.h"
#include "selectionStrategy/TournamentSelection.h"
#include "survivalStrategy/ElitismSurvival.h"

GeneticAlgorithm::GeneticAlgorithm(
    const NGroupingChallenge::CGroupingEvaluator &groupingEvaluator,
    int populationSize,
    double mutationRate,
    double fitnessWeight,
    int tournamentSize,
    double eliteRate,
    double crossoverBias,
    const MySmartPointer<ThreadPool>& threadPool
):
    populationSize(populationSize),
    mutationRate(mutationRate),
    wf(fitnessWeight),
    threadPool(threadPool),
    evaluator(groupingEvaluator, threadPool),
    stagnationCounter(my::makeSmartPtr<int>(0)),
    currentBestIndividual(std::vector<int>(evaluator.getNumberOfPoints(), 0)),
    selectionStrategy(my::makeSmartPtr<TournamentSelection>(tournamentSize)),
    crossoverStrategy(my::makeSmartPtr<UniformCrossover>(crossoverBias)),
    mutationStrategy(my::makeSmartPtr<BitFlipMutation>(evaluator.getNumberOfGroups(), mutationRate, stagnationCounter, 5)),
    survivalStrategy(my::makeSmartPtr<ElitismSurvival>(eliteRate))
{
    std::random_device rd;
    gen.seed(rd());
    initializePopulation();
}

GeneticAlgorithm::GeneticAlgorithm(
    const NGroupingChallenge::CGroupingEvaluator &groupingEvaluator,
    int populationSize,
    double mutationRate,
    double fitnessWeight,
    MySmartPointer<ISelectionStrategy> selectionStrategy,
    MySmartPointer<ICrossoverStrategy> crossoverStrategy,
    MySmartPointer<IMutationStrategy> mutationStrategy,
    MySmartPointer<ISurvivalStrategy> survivalStrategy,
    MySmartPointer<ThreadPool> threadPool
):
    populationSize(populationSize),
    mutationRate(mutationRate),
    wf(fitnessWeight),
    threadPool(std::move(threadPool)),
    evaluator(groupingEvaluator, threadPool),
    stagnationCounter(my::makeSmartPtr<int>(0)),
    currentBestIndividual(std::vector<int>(evaluator.getNumberOfPoints(), 0)),
    selectionStrategy(std::move(selectionStrategy)),
    crossoverStrategy(std::move(crossoverStrategy)),
    mutationStrategy(std::move(mutationStrategy)),
    survivalStrategy(std::move(survivalStrategy))
{
    std::random_device rd;
    gen.seed(rd());
    initializePopulation();
}

void GeneticAlgorithm::initializePopulation() {
    int points = evaluator.getNumberOfPoints();
    for(int i = 0; i < populationSize; i++) {
        std::vector<int> genotype;
        genotype.reserve(points);
        std::uniform_int_distribution<int> dis(evaluator.getLowerGroupBound(), evaluator.getUpperGroupBound());
        for(int j = 0; j < points; j++) {
            genotype.push_back(dis(gen));
        }
        population.emplace_back(std::move(genotype));
    }
}

void GeneticAlgorithm::run() {
    if(population.empty()) {
        throw std::invalid_argument("Population is empty");
    }

    std::vector<double> fitness;
    std::vector<double> diversity;
    evaluatePopulation(fitness, diversity);

    Individual bestInGeneration = findBestIndividual(fitness);
    if(bestInGeneration.getFitness() > currentBestIndividual.getFitness()) {
        currentBestIndividual = std::move(bestInGeneration);
        *stagnationCounter = 0;
    } else {
        (*stagnationCounter)++;
    }

    std::vector<double> compositeFitness = calculateCompositeFitness(fitness, diversity);

    std::vector<Individual> offspring = generateOffspring(compositeFitness);

    std::vector<double> offspringFitness;
    std::vector<double> offspringDiversity;
    evaluatePopulation(offspringFitness, offspringDiversity);
    std::vector<double> compositeOffspringFitness = calculateCompositeFitness(offspringFitness, offspringDiversity);

    std::vector<Individual> newPopulation = survivalStrategy->selectSurvivors(population, compositeFitness, offspring, compositeOffspringFitness, gen);
    population = std::move(newPopulation);

    resetEvaluatorBounds();
}

Individual GeneticAlgorithm::findBestIndividual(const std::vector<double> &fitnesses) const {
    int bestIndex = 0;
    for(int i = 0; i < fitnesses.size(); i++) {
        if(fitnesses[i] > fitnesses[bestIndex]) {
            bestIndex = i;
        }
    }
    return population[bestIndex];
}

Individual& GeneticAlgorithm::retrieveBestIndividual() {
    return currentBestIndividual;
}

void GeneticAlgorithm::evaluatePopulation(std::vector<Individual> &population, std::vector<double> &fitness, std::vector<double> &diversity) {
    evaluator.resetDistanceBounds();
    evaluator.resetDiversityBounds();

    // // TODO REFINE THIS
    std::vector<std::future<std::pair<double, double>>> distanceUpdates;
    const int nThreads = threadPool->numberOfThreads() / 2;
    const int chunkSize = population.size() / nThreads;
    for(int i = 0; i < nThreads; i++) {
        int start = i * chunkSize;
        int end = (i == nThreads - 1) ? population.size() : (i + 1) * chunkSize;
        distanceUpdates.emplace_back(threadPool->enqueue([start, end, &population, this]() {
            double min = -1;
            double max = -1;
            for(int j = start; j < end; j++) {
                double distance = evaluator.updateDistanceAndCentroid(population[j]);
                if(distance > max) max = distance;
                if(distance < min || min == -1) min = distance;
            }
            return std::make_pair(min, max);
        }));
    }
    for(std::future<std::pair<double, double>> &update : distanceUpdates) {
        auto [min, max] = update.get();
        evaluator.updateGlobalDistanceBounds(min, max);
    }



    // evaluator.updateDistanceAndCentroid(population);



    std::future<void> updatingDiversity = threadPool->enqueue([&population, this]() {
        evaluator.updateDiversity(population);
    });
    std::future<std::vector<double>> normalizedFitnessCalculation = threadPool->enqueue([&population, this]() {
        return evaluator.computeNormalizedFitness(population);
    });

    updatingDiversity.get();

    std::future<std::vector<double>> normalizedDiversityCalculation = threadPool->enqueue([&population, this]() {
        return evaluator.computeNormalizedDiversity(population);
    });

    fitness = normalizedFitnessCalculation.get();
    diversity = normalizedDiversityCalculation.get();
}


void GeneticAlgorithm::evaluatePopulation(std::vector<double> &fitness, std::vector<double> &diversity) {
    evaluatePopulation(population, fitness, diversity);
}

std::vector<Individual> GeneticAlgorithm::generateOffspring(const std::vector<double> &compositeFitness) {
    std::vector<Individual> offspring;
    offspring.reserve(populationSize);

    while(offspring.size() < populationSize) {
        Individual parent1 = selectionStrategy->select(population, compositeFitness, gen);
        Individual parent2 = selectionStrategy->select(population, compositeFitness, gen);

        std::vector<Individual> children = crossoverStrategy->crossover(parent1, parent2, gen);
        for(Individual &child : children) {
            mutationStrategy->mutate(child, gen);
            offspring.push_back(std::move(child));
        }
    }

    return offspring;
}

// double GeneticAlgorithm::calculateCompositeFitness(const double fitness, const double diversity) const {
//     return sqrt(((1 - wf * fitness)*(1 - wf * fitness))+((1 - (1-wf) * diversity)*(1 - (1-wf) * diversity)));
// }

double GeneticAlgorithm::calculateCompositeFitness(const double fitness, const double diversity) const {
    return wf * fitness + (1 - wf) * diversity;
}

std::vector<double> GeneticAlgorithm::calculateCompositeFitness(const std::vector<double> &fitness, const std::vector<double> &diversity) const {
    std::vector<double> compositeFitness;
    compositeFitness.reserve(fitness.size());
    for(int i = 0; i < fitness.size(); i++) {
        compositeFitness.push_back(calculateCompositeFitness(fitness[i], diversity[i]));
    }
    return compositeFitness;
}

void GeneticAlgorithm::resetEvaluatorBounds() {
    evaluator.resetDistanceBounds();
    evaluator.resetDiversityBounds();
}
















