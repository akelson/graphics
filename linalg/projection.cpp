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
Vector<float, 2> project(const Matrix<float, 3, 4> &cam, const Vector<float, 4> &v)
{
    const float w = cam(2,0)*v(0) + cam(2,1)*v(1) + cam(2,2)*v(2) + cam(2,3)*v(3);
    return
    {
        (cam(0,0)*v(0) + cam(0,1)*v(1) + cam(0,2)*v(2) + cam(0,3)*v(3)) / w,
        (cam(1,0)*v(0) + cam(1,1)*v(1) + cam(1,2)*v(2) + cam(1,3)*v(3)) / w
    };
};