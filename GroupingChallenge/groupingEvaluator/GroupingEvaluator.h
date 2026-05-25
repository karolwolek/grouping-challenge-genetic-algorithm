#ifndef GROUPING_EVALUATOR_H
#define GROUPING_EVALUATOR_H


#include <vector>

#include "point/Point.h"

using namespace std;

namespace NGroupingChallenge
{
	/**
	 * @class CGroupingEvaluator
	 * @brief Evaluates a given grouping solution based on intra-group distances.
	 *
	 * This class is responsible for evaluating a proposed grouping of points
	 * in an n-dimensional space by computing the sum of pairwise Euclidean distances
	 * for points assigned to the same group.
	 */
	class CGroupingEvaluator
	{
	public:
		/**
		 * @brief Constructs a grouping evaluator with a specified number of groups and a set of points.
		 *
		 * @param iNumberOfGroups The total number of groups in the evaluation.
		 * @param vPoints A vector of points representing the dataset.
		 */
		CGroupingEvaluator(int iNumberOfGroups, const vector<CPoint>& vPoints);

		/**
		* @brief Evaluates the quality of a given grouping solution.
		*
		* This method computes the sum of pairwise Euclidean distances between points
		* that are assigned to the same group. If the solution is invalid (e.g., out-of-bound group indices),
		* it returns `d_WRONG_VALUE`.
		*
		* @param piSolution Pointer to an array representing the group assignment for each point.
		* @return The total sum of distances between points in the same group,
		*         or `d_WRONG_VALUE` if the solution is invalid.
		*/
		double dEvaluate(const int* piSolution) const;

		/**
		 * @brief Evaluates the quality of a grouping solution given as a vector.
		 *
		 * This method is an overload that accepts a pointer to a vector instead of a raw array.
		 * It returns `d_WRONG_VALUE` if the provided pointer is null.
		 *
		 * @param pvSolution Pointer to a vector representing the group assignment for each point.
		 * @return The total sum of distances between points in the same group,
		 *         or `d_WRONG_VALUE` if the solution is invalid.
		 */
		double dEvaluate(const vector<int>* pvSolution) const;

		/**
		 * @brief Evaluates the quality of a grouping solution given as a vector reference.
		 *
		 * If the provided solution vector does not match the size of the dataset, it returns `d_WRONG_VALUE`.
		 * Otherwise, it evaluates the grouping by calling `dEvaluate` on the raw array data.
		 *
		 * @param vSolution A vector representing the group assignment for each point.
		 * @return The total sum of distances between points in the same group,
		 *         or `d_WRONG_VALUE` if the solution is invalid.
		 */
		double dEvaluate(const vector<int>& vSolution) const;

		const vector<CPoint>& vGetPoints() const { return v_points; }

		int iGetNumberOfPoints() const { return (int)v_points.size(); };

		/**
		 * @brief Gets the lower bound for valid group indices.
		 * @return The minimum valid group index.
		 */
		int iGetLowerBound() const { return 1; };

		/**
		 * @brief Gets the upper bound for valid group indices.
		 * @return The maximum valid group index.
		 */
		int iGetUpperBound() const { return i_number_of_groups; }

	private:
		/// A constant representing an invalid evaluation result.
		const double d_WRONG_VALUE = -1;

		/// The number of groups in the evaluation.
		int i_number_of_groups;

		/// A vector containing the points to be grouped.
		vector<CPoint> v_points;
	};
}

#endif