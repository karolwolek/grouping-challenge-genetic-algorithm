#ifndef POINT_H
#define POINT_H

#include <cmath>
#include <vector>

using namespace std;

namespace NGroupingChallenge
{
	/**
	 * @class CPoint
	 * @brief Represents a point in an n-dimensional space.
	 *
	 * This class encapsulates a point in an n-dimensional space by storing a vector
	 * of coordinates. It provides functionality to add coordinates and compute
	 * the Euclidean distance between two points.
	 */
	class CPoint
	{
	public:

		CPoint() = default;
		CPoint(const vector<double>& vCoordinates) : v_coordinates(vCoordinates) {}
		CPoint(const CPoint& cOther) : v_coordinates(cOther.v_coordinates) {}
		CPoint& operator=(const CPoint& cOther) { v_coordinates = cOther.v_coordinates; return *this; }

		/**
		 * @brief Adds a coordinate to the point.
		 *
		 * This method appends a coordinate value to the internal vector, allowing the
		 * representation of points in an n-dimensional space.
		 *
		 * @param dCoordinate The coordinate value to add.
		 */
		void vAddCoordinate(double dCoordinate);

		/**
		 * @brief Adds a coordinate to the point.
		 *
		 * This method appends a coordinate value to the internal vector, allowing the
		 * representation of points in an n-dimensional space.
		 *
		 * @param dCoordinate The coordinate value to add.
		 */
		double dCalculateDistance(const CPoint& cOther) const;

		const vector<double>& vGetCoordinates() const { return v_coordinates; }

	private:
		const double d_WRONG_DISTANCE_VALUE = -1;

		vector<double> v_coordinates;
	};
}

#endif