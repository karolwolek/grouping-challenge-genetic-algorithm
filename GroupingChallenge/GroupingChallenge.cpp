#include <algorithm>
#include <iostream>

#include "../geneticAlgorithm/individual/IdPool.h"
#include "../threadPool/ThreadPool.h"
#include "gaussianGroupingEvaluatorFactory/GaussianGroupingEvaluatorFactory.h"
#include "optimizer/Optimizer.h"
using namespace NGroupingChallenge;

int main()
{

	CGaussianGroupingEvaluatorFactory c_evaluator_factory(6, 100, 5);

	c_evaluator_factory
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0);

	CGroupingEvaluator* pc_evaluator = c_evaluator_factory.pcCreateEvaluator(0);

	COptimizer c_optimizer(*pc_evaluator);

	c_optimizer.vInitialize();

	double time = std::clock();
	for (int i = 0; i < 100; i++)
	{
		c_optimizer.vRunOptimization(100000);
		// c_optimizer.vRunIteration();
	}
	std::cout << std::clock() - time << std::endl;

	delete pc_evaluator;

	return 0;
}