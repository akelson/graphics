#ifndef GEOMETRY_CAMERA_H
#define GEOMETRY_CAMERA_H

#include "linalg/matrix.h"

namespace geometry
{

Matrix<float, 3, 4> create_camera_matrix(float fx, float fy, float cx, float cy)
{
    return Matrix<float, 3, 4>
    {
        {fx, 0.0f, cx, 0.0f},
        {0.0f, fy, cy, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f}
    };
}

};

#endif // GEOMETRY_CAMERA_H