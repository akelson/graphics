#pragma once
#include "linalg/matrix.h"

// A circle defined by its radius and center.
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