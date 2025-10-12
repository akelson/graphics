#pragma once

#include "primatives.h"

namespace rasterizable
{

struct LineSegment
{
    float u(size_t v)
    {
        return dudv * v + u0; 
    }

    int find_next_u(const Vector<size_t, 2> &uv)
    {
        size_t v = uv(1);
        size_t curr_v = curr_uv(1);

        if (done_for_v && curr_v == v) return -1;

        // Vetically outside of the bounding box
        if (v > bbox.max(1) || v < bbox.min(1))
        {
            curr_uv(1) = v;
            done_for_v = true;
            return -1;
        }

        if (curr_v != v)
        {
            curr_uv(1) = v;
            done_for_v = true;
            int next_u = u(v);
            return next_u;
        }
    }

    const AlignedBox<int, 2> bbox;
    const float dudv; // slope of u with respect to v
    const float u0; // u at v = 0

    Vector<size_t, 2> curr_uv{0, 0};
    bool done_for_v = false;
};

}