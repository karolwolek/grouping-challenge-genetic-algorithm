cmake_minimum_required(VERSION 3.29)
project(mini_projekt)

set(CMAKE_CXX_STANDARD 14)

include_directories(GroupingChallenge)

# Raylib
set(RAYLIB_VERSION 5.5)
find_package(raylib ${RAYLIB_VERSION} QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
            raylib
            DOWNLOAD_EXTRACT_TIMESTAMP OFF
            URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
    )
    FetchContent_GetProperties(raylib)
    if (NOT raylib_POPULATED)
        set(FETCHCONTENT_QUIET NO)
        FetchContent_MakeAvailable(raylib)
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # Don't build the supplied examples
    endif()
endif()

add_executable(mini_projekt
        GroupingChallenge/GaussianGroupingEvaluatorFactory/GaussianGroupingEvaluatorFactory.cpp
        GroupingChallenge/GaussianGroupingEvaluatorFactory/GaussianGroupingEvaluatorFactory.h
        GroupingChallenge/GroupingChallenge.cpp
        GroupingChallenge/groupingEvaluator/GroupingEvaluator.cpp
        GroupingChallenge/groupingEvaluator/GroupingEvaluator.h
        GroupingChallenge/optimizer/Optimizer.cpp
        GroupingChallenge/optimizer/Optimizer.h
        GroupingChallenge/point/Point.cpp
        GroupingChallenge/point/Point.h
        geneticAlgorithm/individual/Individual.h
        mySmartPointer/MySmartPointer.h
        mySmartPointer/MySmartPointer.tpp
        mySmartPointer/MyUniqueSmartPointer.h
        mySmartPointer/MyUniqueSmartPointer.tpp
        geneticAlgorithm/individual/Individual.cpp
        geneticAlgorithm/geneticAlgorithm/GeneticAlgorithm.h
        geneticAlgorithm/geneticAlgorithm/GeneticAlgorithm.cpp
        geneticAlgorithm/geneticAlgorithm/selectionStrategy/ISelectionStrategy.h
        geneticAlgorithm/geneticAlgorithm/crossoverStrategy/ICrossoverStrategy.h
        geneticAlgorithm/geneticAlgorithm/mutationStrategy/IMutationStrategy.h
        geneticAlgorithm/geneticAlgorithm/survivalStrategy/ISurvivalStrategy.h
        threadPool/ThreadPool.h
        geneticAlgorithm/myGroupingEvaluator/MyCachedEvaluator.cpp
        geneticAlgorithm/myGroupingEvaluator/MyCachedEvaluator.h
        geneticAlgorithm/soaPoint/SoAPoints.h
        geneticAlgorithm/soaPoint/SoAPoints.cpp
        mySmartPointer/MySmartPointer.h
        geneticAlgorithm/individual/IdPool.h
        geneticAlgorithm/individual/IdPool.cpp
        geneticAlgorithm/geneticAlgorithm/selectionStrategy/TournamentSelection.h
        geneticAlgorithm/geneticAlgorithm/selectionStrategy/TournamentSelection.cpp
        geneticAlgorithm/geneticAlgorithm/mutationStrategy/ScrambleMutation.h
        geneticAlgorithm/geneticAlgorithm/mutationStrategy/ScrambleMutation.cpp
        geneticAlgorithm/geneticAlgorithm/mutationStrategy/BitFlipMutation.h
        geneticAlgorithm/geneticAlgorithm/mutationStrategy/BitFlipMutation.cpp
        geneticAlgorithm/geneticAlgorithm/crossoverStrategy/UniformCrossover.h
        geneticAlgorithm/geneticAlgorithm/crossoverStrategy/UniformCrossover.cpp
        geneticAlgorithm/geneticAlgorithm/survivalStrategy/ElitismSurvival.h
        geneticAlgorithm/geneticAlgorithm/survivalStrategy/ElitismSurvival.cpp)

target_link_libraries(mini_projekt raylib)