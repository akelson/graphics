#include "linalg/matrix.h"
#include "wireframe.h"

namespace geometry
{

Wireframe<int> cube_wireframe()
{
    return Wireframe<int>
    {
        // 8 vertices of a cube
        {
            {{-1, -1, -1}},
            {{ 1, -1, -1}},
            {{ 1,  1, -1}},
            {{-1,  1, -1}},
            {{-1, -1,  1}},
            {{ 1, -1,  1}},
            {{ 1,  1,  1}},
            {{-1,  1,  1}}
        },
        // edges connecting the vertices
        {
            {0, 1}, {1, 2}, {2, 3}, {3, 0}, // bottom face
            {4, 5}, {5, 6}, {6, 7}, {7, 4}, // top face
            {0, 4}, {1, 5}, {2, 6}, {3, 7}  // vertical edges
        }
    };
}

Wireframe<int> pyramid_wireframe()
{
    return Wireframe<int>
    {
        // 5 vertices of a pyramid (square base)
        {
            {{-1, -1, 0}}, // base vertices
            {{ 1, -1, 0}},
            {{ 1,  1, 0}},
            {{-1,  1, 0}},
            {{ 0,  0, 1}}  // apex vertex
        },
        // edges connecting the vertices
        {
            {0, 1}, {1, 2}, {2, 3}, {3, 0}, // base edges
            {0, 4}, {1, 4}, {2, 4}, {3, 4}  // side edges
        }
    };
}

#define INSTANTIATE(T) \
    template struct Wireframe<T>;

INSTANTIATE(float);

} // end namespace geometry