#include "geometry/Mesh.hpp"
#include "geometry/Predicates.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace geometry {

    void Mesh::clear() {
        points.clear();
        mTriangles.clear();
        mConstraints.clear();
    }

    bool Mesh::allTrianglesCcw() {
        for (size_t i = 0; i < mTriangles.size(); ++i) {
            const Triangle& t = mTriangles[i];
            const Point& a = this->points[t.vertices[0]];
            const Point& b = this->points[t.vertices[1]];
            const Point& c = this->points[t.vertices[2]];
            if (orient2D(a, b, c) <= 0.0) {
                return false;
            }
        }
        return true;
    }

    bool Mesh::isDelaunay() {
        const int n = static_cast<int>(this->points.size());
        for (size_t ti = 0; ti < mTriangles.size(); ++ti) {
            const Triangle& t = mTriangles[ti];
            const Point& a = this->points[t.vertices[0]];
            const Point& b = this->points[t.vertices[1]];
            const Point& c = this->points[t.vertices[2]];
            for (int pi = 0; pi < n; ++pi) {
                if (pi == t.vertices[0] || pi == t.vertices[1] || pi == t.vertices[2]) {
                    continue;
                }
                if (inCircle(a, b, c, this->points[pi]) > 0.0) {
                    return false;
                }
            }
        }
        return true;
    }

    int Mesh::addUnique(const Point& point) {
        constexpr double eps = 1e-9;

        for (auto existingPoint : points) {

            if (std::abs(existingPoint.x - point.x) <= eps &&
                std::abs(existingPoint.y - point.y) <= eps) {
                return static_cast<int>(existingPoint.index);
            }
        }
        Point p = point;
        p.index = static_cast<int>(points.size());
        points.push_back(p);
        return p.index;
    }

    void Mesh::addConstraintEdge(int i0, int i1) {
        if (i0 != i1) {
            mConstraints.push_back(Edge(i0, i1));
        }
    }

    void Mesh::addPolylineConstraints(const std::vector<Point>& polyline, bool closed) {
        if (polyline.size() < 2) {
            return;
        }
        const int first = addUnique(polyline.front());
        int previous = first;
        for (size_t i = 1; i < polyline.size(); ++i) {
            const int current = addUnique(polyline[i]);
            addConstraintEdge(previous, current);
            previous = current;
        }

        if (closed && polyline.size() >= 3) {
            addConstraintEdge(previous, first);
        }
    }

    BoundingBox Mesh::getboundingBox() const {
        if (points.empty()) {
            throw std::invalid_argument("Point vector is empty");
        }

        BoundingBox box{points[0].x, points[0].x, points[0].y, points[0].y};

        for (const auto& p : points) {
            box.minX = std::min(box.minX, p.x);
            box.maxX = std::max(box.maxX, p.x);
            box.minY = std::min(box.minY, p.y);
            box.maxY = std::max(box.maxY, p.y);
        }
        return box;
    }

    std::vector<Edge>& Mesh::constraints() {
        return mConstraints;
    }

    const std::vector<Edge>& Mesh::constraints() const {
        return mConstraints;
    }

    std::vector<Triangle>& Mesh::triangles() {
        return mTriangles;
    }

    const std::vector<Triangle>& Mesh::triangles() const {
        return mTriangles;
    }
} // namespace geometry
