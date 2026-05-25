#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include <raylib.h> // Include Raylib header
#include <random>
#include <unordered_map>
#include <vector>

#include "../../geneticAlgorithm/geneticAlgorithm/GeneticAlgorithm.h"
#include "groupingEvaluator/GroupingEvaluator.h"

using namespace std;

namespace NGroupingChallenge
{
	/**
	 * @class COptimizer
	 * @brief Implements a simple optimization algorithm for grouping evaluation.
	 *
	 * This class attempts to find an optimal grouping solution by iteratively generating
	 * random candidates and evaluating their fitness. The best solution found so far is stored.
	 */
	class COptimizer
	{
	public:

		template <typename T>
			T clamp(const T& value, const T& min, const T& max) {
			if (value < min) return min;
			if (value > max) return max;
			return value;
		}
		/**
		 * @brief Constructs an optimizer using a given grouping evaluator.
		 *
		 * @param cEvaluator Reference to the grouping evaluator used for fitness evaluation.
		 */
		COptimizer(CGroupingEvaluator& cEvaluator);
		~COptimizer();

		/**
		 * @brief Initializes the optimizer by setting the best fitness to the maximum possible value
		 *        and preparing the best solution storage.
		 */
		void vInitialize();

		void vRunOptimization(int x);

		/**
		 * @brief Runs a single iteration of the optimization process.
		 *
		 * This method generates a random grouping solution, evaluates its fitness,
		 * and updates the best-known solution if the new one is better.
		 * The current best fitness value is printed to standard output.
		 */
		void vRunIteration();

		vector<int>* pvGetCurrentBest() { return &v_current_best; }

	private:
		GeneticAlgorithm* geneticAlgorithm;

		/// Reference to the grouping evaluator for fitness computation.
		CGroupingEvaluator& c_evaluator;

		/// The best fitness value found so far.
		double d_current_best_fitness;

		/// The best fitness value found so far.
		vector<int> v_current_best;

		/// Random number generator for sampling candidate solutions.
		mt19937 c_random_engine;

		// Raylib related members
		unordered_map<int, Color> group_to_color;
		std::vector<CPoint> points;
		int generation = 0;
		const int SCREEN_WIDTH = 800;
		const int SCREEN_HEIGHT = 800;
		const int POINT_RADIUS = 10;
		const int SCREEN_PADDING = 50;
		const int FPS = 60;

		// Dynamic scaling variables
		double min_x, max_x, min_y, max_y;
	};
}

#endif