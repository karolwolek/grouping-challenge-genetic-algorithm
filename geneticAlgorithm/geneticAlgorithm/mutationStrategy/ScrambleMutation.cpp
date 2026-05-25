//
// Created by Karol Laptop on 27.01.2025.
//

#include "ScrambleMutation.h"

#include "../../individual/Individual.h"

ScrambleMutation::ScrambleMutation(int numberOfGroups, double mutationRate) : numberOfGroups(numberOfGroups), mutationRate(mutationRate){}

void ScrambleMutation::mutate(Individual &individual, std::mt19937 &gen) {
    for(int i = 0; i < individual.getGenotype().size(); i++){
        if(std::uniform_real_distribution<double>(0, 1)(gen) < mutationRate){
            int j = std::uniform_int_distribution<int>(0, individual.getGenotype().size() - 1)(gen);
            int k = std::uniform_int_distribution<int>(0, individual.getGenotype().size() - 1)(gen);
            if(j > k){
                std::swap(j, k);
            }
            std::vector<int>& genotype = individual.getGenotype();
            std::vector<int> scrambled;
            for(int l = 0; l < j; l++){
                scrambled.push_back(genotype[l]);
            }
            for(int l = k; l >= j; l--){
                scrambled.push_back(genotype[l]);
            }
            for(int l = k + 1; l < genotype.size(); l++){
                scrambled.push_back(genotype[l]);
            }
            genotype = scrambled;
        }
    }
}
