#ifndef RASTERIZATION_RENDER_H
#define RASTERIZATION_RENDER_H

#include "rasterization/rasterizable.h"
#include "geometry/wireframe.h"
#include "linalg/projection.h"

namespace rasterizable
{

template <typename T_Plotter, typename T_ProjectionMatrix>
void render(T_Plotter &plotter, const T_ProjectionMatrix &m, const geometry::Wireframe<float> &wireframe)
{
    for (const auto &edge : wireframe.edges)
    {
        const Vector<float, 3> v0 = wireframe.vertices[edge[0]];
        const Vector<float, 3> v1 = wireframe.vertices[edge[1]];

        const Vector<int, 2> p0 = project(m, v0).template cast<int>();
        const Vector<int, 2> p1 = project(m, v1).template cast<int>();

        geometry::primatives::LineSegment<int> seg{p0, p1};

        LineSegment seg_raster = 
            make_rasterizable_line_segment(seg);

        rasterize(plotter, seg_raster);
    }
}

} // end namespace rasterizable

#endif // RASTERIZATION_RENDER_H