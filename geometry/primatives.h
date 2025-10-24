#ifndef GEOMETRY_PRIMATIVES_H
#define GEOMETRY_PRIMATIVES_H

#include "linalg/matrix.h"
#include <optional>

namespace geometry::primatives
{

/**
 * A circle defined by its radius and center.
 */
struct Circle
{
    float R;
    Vector<float, 2> x0{};
};

/**
  * A line segemnt defined by two endpoints.
  */
template <typename T>
struct LineSegment
{
    Vector<T, 2> p0{};
    Vector<T, 2> p1{};
};

// An axis-aligned box defined by its minimum and maximum corners.
template <typename T, size_t N>
struct AlignedBox
{
    Vector<T, N> min{};
    Vector<T, N> max{};

    bool contains(const Vector<T, N> &p) const
    {
        for (size_t i = 0; i < N; i++)
        {
            if (p(i) < min(i) || p(i) > max(i)) return false;
        }
        return true;
    }
};

#if 0
template <typename T>
std::optional<LineSegment<T>> trim_line_segment(const LineSegment<T> &seg, const AlignedBox<T, 2> &box)
{
    LineSegment<T> result = seg;

    // Ensure p0 is to the left of p1
    if (result.p0(0) > result.p1(0))
    {
        std::swap(result.p0, result.p1);
    }

    // Check if the line segment is completely to the left or right of the box.
    if (result.p0(0) > box.max(0)) return std::nullopt; // Right of box
    if (result.p1(0) < box.min(0)) return std::nullopt; // Left of box

    // If p0 is left of the box, then find the intersection with the left edge
    if (result.p0(0) < box.min(0))
    {
        const Vector<T, 2> dir = result.p1 - result.p0;
        const float slope = dir(1) / dir(0);
        result.p0(1) = result.p0(1) + m * (box.min(0) - result.p0(0));
        result.p0(0) = box.min(0);
    }
    // TODO: Finish 
}
#endif

} // end namespace geometry::primatives

#endif // GEOMETRY_PRIMATIVES_H