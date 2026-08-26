#pragma once

#include "Edge.hpp"
#include "Point.hpp"
#include "Triangle.hpp"

#include <vector>

namespace geometry {

    struct BoundingBox {
        double minX, maxX;
        double minY, maxY;
    };

    class Mesh {
      public:
        std::vector<Point>& points();
        const std::vector<Point>& points() const;
        std::vector<Triangle>& triangles();
        const std::vector<Triangle>& triangles() const;
        std::vector<Edge>& constraints();
        const std::vector<Edge>& constraints() const;

        void clear();
        bool allTrianglesCcw();
        bool isDelaunay();

        int addUnique(const Point& point);
        void addConstraintEdge(int i0, int i1);
        void addPolylineConstraints(const std::vector<Point>& polyline, bool closed);
        BoundingBox getboundingBox() const;

      private:
        std::vector<Point> mPoints;
        std::vector<Edge> mConstraints;
        std::vector<Triangle> mTriangles;
    };

} // namespace geometry
