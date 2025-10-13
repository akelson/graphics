#pragma once

#include "primatives.h"

namespace rasterizable
{

struct LineGradualPositiveSlope
{
    void init_v(size_t v)
    {
        if (v < cursor(1))
        {
            done_for_v = true;
            return;
        }
        done_for_v = false;
    }

    int find_next_u(int cur_u)
    {
        if (done_for_v) return -1;

        const int u = cursor(0);
        ++cursor(0);
        target_dv_du += dv_du;
        curr_dv_du(1) += dv_du(1);

        if (target_dv_du(0) > curr_dv_du(0))
        {
            ++cursor(1);
            curr_dv_du(0) += dv_du(1);
            done_for_v = true;
        }
        return cursor(0);
    }

    const Vector<int, 2> dv_du;

    Vector<int, 2> cursor;
    Vector<int, 2> target_dv_du;
    Vector<int, 2> curr_dv_du;
    bool done_for_v = false;
};

struct LineSegmentGradualPositiveSlope
{
    void init_v(size_t v)
    {
        // Vetically outside of the bounding box
        if (v > bbox.max(1) || v < bbox.min(1))
        {
            done_for_v = true;
            return;
        }
        done_for_v = false;
    }

    int find_next_u(size_t cur_u)
    {
        if (done_for_v) return -1;

        int curr_u = curr_uv(0);
    }

    const AlignedBox<int, 2> bbox;
    Vector<size_t, 2> curr_uv{0, 0};
    bool done_for_v = false;
};

}