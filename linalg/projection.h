#ifndef LINALG_PROJECTION_H
#define LINALG_PROJECTION_H

#include "matrix.h"

// Orthographic projection from 3D to 2D
Vector<float, 2> project(const Matrix<float, 2, 3> &proj, const Vector<float, 3> &v);

// Camera projection from 3D to 2D
Vector<float, 2> project(const Matrix<float, 3, 4> &cam, const Vector<float, 3> &v);

#endif // LINALG_PROJECTION_H