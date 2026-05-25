//
// Created by Karol Laptop on 22.01.2025.
//

#include "SoAPoints.h"

//TODO CHECK THIS CONSTRUCTOR VALIDITY
SoAPoints::SoAPoints(SoAPoints &&other) noexcept :
    coords(std::move(other.coords)), points(other.points), dimensions(other.dimensions) {
    other.coords.clear();
}

SoAPoints::SoAPoints(std::vector<double> &&coords, int points, int dimensions) :
    coords(std::move(coords)), points(points), dimensions(dimensions) {}

SoAPoints &SoAPoints::operator=(const SoAPoints &other) {
    if(&other != this) {
        coords = other.coords;
        dimensions = other.dimensions;
        points = other.points;
    }
    return *this;
}

SoAPoints &SoAPoints::operator=(SoAPoints &&other) noexcept {
    if(&other != this) {
        //
        coords = std::move(other.coords);
        other.coords.clear();
        //
        dimensions = other.dimensions;
        points = other.points;
    }
    return *this;
}

/**
 *
 * @param point 0 indexing
 * @param dimension 0 indexing
 * @return coord on that place
 */
double &SoAPoints::operator()(const int point, const int dimension) {
    return coords[dimension * points + point];
}

/**
 *
 * @param point 0 indexing
 * @param dimension 0 indexing
 * @return coord on that place
 */
double SoAPoints::operator()(const int point, const int dimension) const {
    // x1 x2 x3 x4 | y1 y2 y3 y4 | z1 z2 z3 z4 | z5 z6 z7 z8 etc...
    return coords[dimension * points + point];
}

bool SoAPoints::initialize(const std::vector<NGroupingChallenge::CPoint> &points) {
    if(points.empty()) {
        return false;
    }
    this->points = points.size();
    this->dimensions = points.front().vGetCoordinates().size();

    coords.reserve(this->points * this->dimensions);
    for(int i = 0; i < this->points * dimensions; i++) {
        coords.push_back(0);
    }

    int nextPoint = 0;
    for(const NGroupingChallenge::CPoint &point : points) {
        int dimension = 0;
        for(double coord : point.vGetCoordinates()) {
            this->operator()(nextPoint, dimension) = coord;
            dimension++;
        }

        nextPoint++;
    }

    // this->points = points.size();
    // dimensions = findCPointNumOfDimensions(points.front());
    // coords.reserve(this->points * dimensions);
    // for(int i = 0; i < this->points * dimensions; i++) {
    //     coords.push_back(0);
    // }
    // //
    //
    // NGroupingChallenge::CPoint testPoint;
    // for(std::size_t i = 0; i < dimensions; i++) {
    //     testPoint.vAddCoordinate(0.0);
    // }
    //
    // // I think 0 indexing like for arrays is better, since
    // // operators work on zero indexing
    // int nextPoint = 0;
    //
    // for(const NGroupingChallenge::CPoint &point : points) {
    //     const double d_0 = point.dCalculateDistance(testPoint);
    //     const double m_0 = d_0 * d_0;
    //     for(int dimension = 0; dimension < dimensions; dimension++) {
    //         NGroupingChallenge::CPoint unitPoint;
    //         for(std::size_t i = 0; i < dimensions; i++) {
    //             unitPoint.vAddCoordinate( i == dimension ? 1.0 : 0.0);
    //         }
    //         const double d_i = point.dCalculateDistance(unitPoint);
    //         const double m_i = d_i * d_i;
    //
    //         this->operator()(nextPoint, dimension) = (1.0 + m_0 - m_i) / 2.0;
    //     }
    //
    //     nextPoint++;
    // }
    return true;
}


int SoAPoints::findCPointNumOfDimensions(const NGroupingChallenge::CPoint &point) {
    if(point.dCalculateDistance(point) == -1) {
        // the point dimensions vector is empty !!!
        return 0;
    }

    int dimensions = 1;
    NGroupingChallenge::CPoint testPoint;
    testPoint.vAddCoordinate(1.0);

    double distance = point.dCalculateDistance(testPoint);
    while(distance == -1) {
        testPoint.vAddCoordinate(1.0);
        dimensions++;
        distance = point.dCalculateDistance(testPoint);
    }

    return dimensions;
}


