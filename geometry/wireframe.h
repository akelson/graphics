#ifndef GEOMETRY_WIREFRAME_H
#define GEOMETRY_WIREFRAME_H

#include <vector>
#include "linalg/matrix.h"
#include "geometry/geometry.h"
#include <span>

namespace geometry
{

template <typename T>
struct Wireframe
{
    std::vector<Vector<T, 3>> vertices;
    std::vector<std::array<size_t, 2>> edges; // pairs of vertex indices    

    void transform(const Matrix<T, 3, 3> &m)
    {
        for (auto &v : vertices)
        {
            v = m * v;
        }
    }

    void translate(const Vector<T, 3> &t)
    {
        for (auto &v : vertices)
        {
            v += t;
        }
    }

    // TODO: Delete
    template <typename U>
    Wireframe<U> cast() const
    {
        Wireframe<U> result;
        result.vertices.resize(vertices.size());
        for (size_t i = 0; i < vertices.size(); i++)
        {
            result.vertices[i] = vertices[i].template cast<U>();
        }
        result.edges = edges;
        return result;
    }
};

Wireframe<int> cube_wireframe();
Wireframe<int> pyramid_wireframe();

} // end namespace geometry

#endif // GEOMETRY_WIREFRAME_H