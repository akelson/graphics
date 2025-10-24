#pragma once

#include "geometry/primatives.h"
#include "geometry/geometry.h"
#include <tuple>

namespace rasterizable
{

struct LineSegmentGradual
{
    const Vector<int, 2> dv_du;
    const Vector<int, 2> p0;
    const int max_u;
};

struct RasterizableLineSegment
{
    LineSegmentGradual line;
    bool transposed;
};

RasterizableLineSegment make_rasterizable_line_segment(LineSegment<int> &seg)
{
    const bool steep = is_steep(direction(seg));

    // If the line is steep we swap the u and v coordinates
    if (steep)
    {
        std::swap(seg.p0(0), seg.p0(1));
        std::swap(seg.p1(0), seg.p1(1));
    }

    // Ensure p0 is to the left of p1
    if (seg.p0(0) > seg.p1(0))
    {
        std::swap(seg.p0, seg.p1);
    }

    LineSegmentGradual result{
        .dv_du = {direction(seg)(1), direction(seg)(0)},
        .p0 = seg.p0,
        .max_u = seg.p1(0)
    };

    return {result, steep};
}

template <typename T_Plotter>
void rasterize(T_Plotter &plotter, const RasterizableLineSegment &r)
{
    const LineSegmentGradual &l = r.line;

    Vector<int, 2> cursor = l.p0;
    int dv_times_n = 0;

    while (cursor(0) <= l.max_u)
    {
        if (r.transposed)
        {
            plotter.set_px({cursor(1), cursor(0)});
        }
        else
        {
            plotter.set_px({cursor(0), cursor(1)});
        }

        ++cursor(0); // Increment cursor u
        dv_times_n += l.dv_du(0); // Accumulate dv * n
        if (dv_times_n >= l.dv_du(1))
        {
            ++cursor(1); // Increment cursor v
            dv_times_n -= l.dv_du(1); // subtract du
        }
    }
}

}