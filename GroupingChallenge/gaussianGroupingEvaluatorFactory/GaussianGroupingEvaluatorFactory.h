#ifndef GAUSSIAN_GROUPING_EVALUATOR_FACTORY_H
#define GAUSSIAN_GROUPING_EVALUATOR_FACTORY_H


#include <random>
#include <vector>

#include "groupingEvaluator/GroupingEvaluator.h"

using namespace std;

namespace NGroupingChallenge
{
	/**
	 * @class CDimension
	 * @brief Represents a single dimension in an n-dimensional space with Gaussian properties.
	 *
	 * This class is responsible for generating random means and standard deviations for
	 * Gaussian distributions within specified ranges.
	 */
	class CDimension
	{
	public:

		/**
		 * @brief Constructs a dimension with specified mean and standard deviation ranges.
		 *
		 * @param dMeanMin Minimum mean value.
		 * @param dMeanMax Maximum mean value.
		 * @param dStandardDeviationMin Minimum standard deviation value.
		 * @param dStandardDeviationMax Maximum standard deviation value.
		 * @param cRandomEngine Random number generator.
		 */
		CDimension(double dMeanMin, double dMeanMax, double dStandardDeviationMin, double dStandardDeviationMax, mt19937& cRandomEngine);

		/**
		 * @brief Generates a random mean within the specified range.
		 * @return A randomly generated mean value.
		 */
		double dGenerateRandomMean();

		/**
		 * @brief Generates a random standard deviation within the specified range.
		 *        Ensures the standard deviation is positive by setting it to a default value if necessary.
		 * @return A randomly generated standard deviation.
		 */
		double dGenerateRandomStandardDeviation();

	private:
		const double d_DEFAULT_STANDARD_DEVIATION_VALUE = 1.0;

		uniform_real_distribution<double> c_mean_uniform_distribution;
		uniform_real_distribution<double> c_standard_deviation_uniform_distribution;
		mt19937& c_random_engine;
	};

	/**
	 * @class CUnivariateGaussianDistribution
	 * @brief Represents a univariate (single dimension) Gaussian (normal) distribution.
	 *
	 * This class models a normal distribution with a given mean and standard deviation
	 * and provides a method to generate random numbers from it.
	 */
	class CUnivariateGaussianDistribution
	{
	public:

		/**
		 * @brief Constructs a univariate Gaussian distribution.
		 *
		 * @param dMean Mean of the distribution.
		 * @param dStandardDeviation Standard deviation of the distribution.
		 * @param cRandomEngine Random number generator.
		 */
		CUnivariateGaussianDistribution(double dMean, double dStandardDeviation, mt19937& cRandomEngine);

		/**
		 * @brief Generates a random number based on the Gaussian distribution.
		 * @return A normally distributed random number.
		 */
		double dGenerateRandomNumber();

	private:
		normal_distribution<double> c_normal_distribution;
		mt19937& c_random_engine;
	};

	/**
	 * @class CMultivariateGaussianDistribution
	 * @brief Represents a multivariate Gaussian distribution across multiple dimensions.
	 *
	 * This class consists of multiple univariate Gaussian distributions, each corresponding
	 * to a dimension, and generates random points in n-dimensional space.
	 */
	class CMultivariateGaussianDistribution
	{
	public:

		/**
		 * @brief Constructs a multivariate Gaussian distribution from multiple dimensions.
		 *
		 * @param vDimensions A vector of dimensions defining the distribution.
		 * @param cRandomEngine Random number generator.
		 */
		CMultivariateGaussianDistribution(vector<CDimension>& vDimensions, mt19937& cRandomEngine);

		/**
		 * @brief Generates a random point from the multivariate Gaussian distribution.
		 * @return A randomly generated point in n-dimensional space.
		 */
		CPoint cGenerateRandomPoint();

	private:
		vector<CUnivariateGaussianDistribution> v_univariate_gaussian_distributions;
	};

	/**
	 * @class CGaussianGroupingEvaluatorFactory
	 * @brief Factory class for generating Gaussian grouping evaluators.
	 *
	 * This class constructs and initializes multivariate Gaussian distributions and generates
	 * points based on those distributions to be used in clustering or grouping evaluations.
	 */
	class CGaussianGroupingEvaluatorFactory
	{
	public:

		/**
		 * @brief Constructs a Gaussian grouping evaluator factory with specified parameters.
		 *
		 * @param iNumberOfGroups Number of groups in the evaluation.
		 * @param iNumberOfPoints Number of points to generate.
		 * @param iNumberOfMultivariateGaussianDistributions Number of multivariate Gaussian distributions.
		 */
		CGaussianGroupingEvaluatorFactory(int iNumberOfGroups, int iNumberOfPoints, int iNumberOfMultivariateGaussianDistributions);

		/**
		* @brief Adds a new dimension to the factory's configuration.
		*
		* @param dMeanMin Minimum mean value for the new dimension.
		* @param dMeanMax Maximum mean value for the new dimension.
		* @param dStandardDeviationMin Minimum standard deviation for the new dimension.
		* @param dStandardDeviationMax Maximum standard deviation for the new dimension.
		* @return Reference to this factory instance (for method chaining).
		*/
		CGaussianGroupingEvaluatorFactory& cAddDimension(double dMeanMin, double dMeanMax, double dStandardDeviationMin, double dStandardDeviationMax);

		/**
		 * @brief Creates a Gaussian grouping evaluator with a random seed.
		 * @return Pointer to a newly created grouping evaluator.
		 */
		CGroupingEvaluator* pcCreateEvaluator();

		/**
		* @brief Creates a Gaussian grouping evaluator with a specified seed.
		*
		* @param iSeed The random seed value.
		* @return Pointer to a newly created grouping evaluator.
		*/
		CGroupingEvaluator* pcCreateEvaluator(unsigned int iSeed);

	private:
		/// Number of groups in the evaluation.
		const int i_NUMBER_OF_GROUPS_MIN_VALUE = 1;

		/// Number of points to generate.
		const int i_NUMBER_OF_POINTS_MIN_VALUE = 1;

		/// Number of multivariate Gaussian distributions.
		const int i_NUMBER_OF_MULTIVARIATE_GAUSSIAN_DISTRIBUTIONS_MIN_VALUE = 1;

		/**
		 * @brief Creates multivariate Gaussian distributions.
		 * @return A pointer to a vector of generated distributions.
		 */
		vector<CMultivariateGaussianDistribution>* pv_create_multivariate_gaussian_distributions();

		/**
		 * @brief Generates a set of points based on the created Gaussian distributions.
		 *
		 * @param vMultivariateGaussianDistributions The distributions to sample from.
		 * @return A pointer to a vector of generated points.
		 */
		vector<CPoint>* pv_create_points(vector<CMultivariateGaussianDistribution>& vMultivariateGaussianDistributions);

		int i_number_of_groups;
		int i_number_of_points;
		int i_number_of_multivariate_gaussian_distributions;

		/// List of dimensions for the Gaussian distributions.
		vector<CDimension> v_dimensions;
		mt19937 c_random_engine;
	};
}

#endif