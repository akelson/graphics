#ifndef RASTERIZATION_RASTERIZABLE_H
#define RASTERIZATION_RASTERIZABLE_H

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

struct LineSegment
{
    LineSegmentGradual line;
    bool transposed;
};

LineSegment make_rasterizable_line_segment(geometry::primatives::LineSegment<int> &seg);

template <typename T_Plotter>
void rasterize(T_Plotter &plotter, const LineSegment &r)
{
    const LineSegmentGradual &l = r.line;
    const bool positive_slope = l.dv_du(0) >= 0;
    const int dv = positive_slope ? l.dv_du(0) : -l.dv_du(0);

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
        dv_times_n += dv; // Accumulate dv * n
        if (dv_times_n >= l.dv_du(1))
        {
            if (positive_slope)
            {
                ++cursor(1); // Increment cursor v
            }
            else
            {
                --cursor(1); // Decrement cursor v
            }
            dv_times_n -= l.dv_du(1); // subtract du
        }
    }
}

}

#endif // RASTERIZATION_RASTERIZABLE_H