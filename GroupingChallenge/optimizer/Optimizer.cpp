#include "Optimizer.h"

#include <iostream>

#include <algorithm> // For std::min and std::max

#include <ostream>
#include <raylib.h> // Include Raylib header

#include "../../geneticAlgorithm/individual/Individual.h"

using namespace NGroupingChallenge;

COptimizer::COptimizer(CGroupingEvaluator& cEvaluator)
	: c_evaluator(cEvaluator)
{
	random_device c_seed_generator;
	c_random_engine.seed(c_seed_generator());

	// Initialize color map
	group_to_color = {
		{1, BLUE}, {2, GREEN}, {3, RED}, {4, DARKGREEN},
		{5, ORANGE}, {6, PURPLE}, {7, SKYBLUE}, {8, MAGENTA},
		{9, BROWN}, {10, DARKPURPLE}
	};
}

COptimizer::~COptimizer() {
	delete geneticAlgorithm;
	CloseWindow();
}

void COptimizer::vInitialize()
{
	numeric_limits<double> c_double_limits;
	d_current_best_fitness = c_double_limits.max();

	v_current_best.clear();
	v_current_best.resize(c_evaluator.iGetNumberOfPoints());

	geneticAlgorithm = new GeneticAlgorithm(
		c_evaluator,
		500,
		0.05,
		0.8,
		5,
		0.1,
		0.7,
		my::makeSmartPtr<ThreadPool>());


	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Genetic Algorithm 2D Visualization");
	SetTargetFPS(FPS);
	points = c_evaluator.vGetPoints();

	if (!points.empty()) {
		min_x = max_x = points[0].vGetCoordinates()[0];
		min_y = max_y = points[0].vGetCoordinates()[1];
	}

	for (const auto& point : points) {
		const auto& coords = point.vGetCoordinates();
		min_x = std::min(min_x, coords[0]);
		max_x = std::max(max_x, coords[0]);
		min_y = std::min(min_y, coords[1]);
		max_y = std::max(max_y, coords[1]);
	}

	// Add padding
	double padding_factor = 0.05; // 5% padding
	double x_padding = (max_x - min_x) * padding_factor;
	double y_padding = (max_y - min_y) * padding_factor;

	min_x -= x_padding;
	max_x += x_padding;
	min_y -= y_padding;
	max_y += y_padding;
}

void COptimizer::vRunOptimization(int x)
{
	while (!WindowShouldClose()) {
		// Run an optimization iteration if generation limit not reached
		if (generation < x) {
			this->vRunIteration();
			generation++;
		}

		BeginDrawing();
		ClearBackground(RAYWHITE);

		for (size_t i = 0; i < points.size(); i++) {
			CPoint& point = points[i];
			std::vector<double> coordinates = point.vGetCoordinates();

			float normalized_x = static_cast<float>((coordinates[0] - min_x) / (max_x - min_x));
			float normalized_y = static_cast<float>((coordinates[1] - min_y) / (max_y - min_y));

			float x = SCREEN_PADDING + normalized_x * (SCREEN_WIDTH - 2 * SCREEN_PADDING);
			float y = SCREEN_PADDING + (1.0f - normalized_y) * (SCREEN_HEIGHT - 2 * SCREEN_PADDING);

			x = clamp(x, static_cast<float>(SCREEN_PADDING), static_cast<float>(SCREEN_WIDTH - SCREEN_PADDING));
			y = clamp(y, static_cast<float>(SCREEN_PADDING), static_cast<float>(SCREEN_HEIGHT - SCREEN_PADDING));

			Color color = group_to_color.at(v_current_best[i]);
			DrawCircle(static_cast<int>(x), static_cast<int>(y), POINT_RADIUS, color);
		}

		DrawText(("Generation: " + std::to_string(generation)).c_str(), 10, 10, 20, DARKGRAY);
		DrawText(("Fitness: " + std::to_string(d_current_best_fitness)).c_str(), 10, 30, 20, DARKGRAY);

		EndDrawing();
	}
}

void COptimizer::vRunIteration()
{
	geneticAlgorithm->run();
	Individual bestIndividual = geneticAlgorithm->retrieveBestIndividual();
	std::vector<int> genotype = bestIndividual.getGenotype();
	double fitness = bestIndividual.getSumOfDistances();

	if (fitness < d_current_best_fitness)
	{
		d_current_best_fitness = fitness;
		v_current_best = genotype;
	}

	// std::cout << "Current best fitness: " << d_current_best_fitness << std::endl;
}