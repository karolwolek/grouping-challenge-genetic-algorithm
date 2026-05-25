//
// Created by Karol Laptop on 22.01.2025.
//

#ifndef SOAPOINT_H
#define SOAPOINT_H

#include <vector>

#include "point/Point.h"

class SoAPoints {
public:
    SoAPoints() = default;
    SoAPoints(std::vector<double> &&coords, int points, int dimensions);
    SoAPoints(const SoAPoints &other) = default;
    SoAPoints(SoAPoints &&other) noexcept;

    ~SoAPoints() = default;

    bool initialize(const std::vector<NGroupingChallenge::CPoint> &points);

    SoAPoints &operator=(const SoAPoints &other);
    SoAPoints &operator=(SoAPoints &&other) noexcept;

    int numberOfPoints() const { return points; }
    int numberOfDimensions() const { return dimensions; }

    double operator()(int point, int dimension) const;
    double& operator()(int point, int dimension);

private:
    static int findCPointNumOfDimensions(const NGroupingChallenge::CPoint &point);

    std::vector<double> coords;
    int points = 0;
    int dimensions = 0;
};



#endif //SOAPOINT_H
