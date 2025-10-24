#include "linalg/matrix.h"

// Orthographic projection from 3D to 2D
Vector<float, 2> project(const Matrix<float, 2, 3> &proj, const Vector<float, 3> &v)
{
    return
    {
        {
            proj(0,0)*v(0) + proj(0,1)*v(1) + proj(0,2)*v(2),
            proj(1,0)*v(0) + proj(1,1)*v(1) + proj(1,2)*v(2)
        }
    };
}

// Camera projection from 3D to 2D
Vector<float, 2> project(const Matrix<float, 3, 4> &cam, const Vector<float, 3> &v)
{
    // TODO: There is probably a more efficient way to do this
    Vector<float, 3> uvw = cam * Vector<float, 4>{v(0), v(1), v(2)};
    Vector<float, 2> uv{uvw(0) / uvw(2), uvw(1) / uvw(2)};
    return uv;
};