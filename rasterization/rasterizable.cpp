#include "rasterization/rasterizable.h"

using geometry::is_steep;
using geometry::direction;

namespace rasterizable
{

LineSegment make_rasterizable_line_segment(geometry::primatives::LineSegment<int> &seg)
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

} // end namespace rasterizable