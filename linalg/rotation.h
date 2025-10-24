#ifndef LINALG_ROTATION_H
#define LINALG_ROTATION_H

#include "matrix.h"

template <typename T>
Matrix<T, 2, 2> rotation_matrix(float theta);

template <typename T>
Matrix<T, 3, 3> rotation_matrix_from_euler(float alpha, float beta, float gamma, bool intrinsic=false);

#endif // LINALG_ROTATION_H