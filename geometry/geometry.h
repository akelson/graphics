#ifndef GEOMETRY_GEOMETRY_H
#define GEOMETRY_GEOMETRY_H

#include <tuple>
#include "primatives.h"

namespace geometry
{

/**
 * Returns the direction vector of a line segment from p0 to p1.
 */
template <typename T>
Vector<T, 2> direction(const primatives::LineSegment<T>& l)
{
    return l.p1 - l.p0;
}

/**
 * Returns true if the line segment is steep (i.e., its vertical component is greater than its horizontal component).
 */
template <typename T>
bool is_steep(Vector<T, 2> dir)
{
    return std::abs(dir(1)) > std::abs(dir(0));
}

/**
 * Returns the slope (dy/dx) given the direction vector of a line segment.
 */
template <typename T>
float slope(const Vector<T, 2>& dir)
{
    return dir(1) / dir(0);
}

/**
 * Returns slope and intercept of the line segment in the form y = mx + b.
 */
template <typename T>
std::tuple<float, float> slope_intercept(const primatives::LineSegment<T>& l)
{
    Vector<T, 2> dir = direction(l);
    float m = slope(dir);
    float b = l.p0(1) - m * l.p0(0);
    return {m, b};
}

} // end namespace geometry

#endif // GEOMETRY_GEOMETRY_H