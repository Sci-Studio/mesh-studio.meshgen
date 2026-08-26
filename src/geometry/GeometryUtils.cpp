#include "geometry/GeometryUtils.hpp"

#include <cmath>

namespace geometry {

    double degreeToRadians(const double& degree) {
        return degree * kDegreeToRadian;
    }

    double ccwSpanDegrees(const double& startAngleDegree, const double& endAngleDegree) {
        double spanAngleDegree = endAngleDegree - startAngleDegree;
        while (spanAngleDegree <= 0.0) {
            spanAngleDegree += 360.0;
        }
        while (spanAngleDegree > 360.0) {
            spanAngleDegree -= 360.0;
        }
        return spanAngleDegree;
    }

    Point pointOnCircle(const double& centerX, const double& centerY, const double& radius,
                        const double& angleDegree) {
        const double angleRadian = degreeToRadians(angleDegree);
        Point point;
        point.x = centerX + radius * std::cos(angleRadian);
        point.y = centerY + radius * std::sin(angleRadian);
        point.type = PointType::NORMAL;
        return point;
    }

} // namespace geometry
