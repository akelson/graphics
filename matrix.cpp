#include <array>
#include "matrix.h"

template <typename T, size_t N>
Matrix<T, N, N> DiagonalMatrix(const Vector<T, N> &v)
{
    Matrix<T, N, N> result = Matrix<T, N, N>::Zeros();
    for (size_t i = 0; i < N; i++)
    {
        result(i, i) = v(i);
    }
    return result;
}

template <typename T, size_t N>
const T & Vector<T, N>::operator ()(size_t i) const
{
    return coeffs[i];
}

template <typename T, size_t N>
T & Vector<T, N>::operator ()(size_t i)
{
    return coeffs[i];
}

template <typename T, size_t N, size_t M>
const T & Matrix<T, N, M>::operator ()(size_t i, size_t j) const
{
    return coeffs[i][j];
}

template <typename T, size_t N, size_t M>
T & Matrix<T, N, M>::operator ()(size_t i, size_t j)
{
    return coeffs[i][j];
}

template <typename T, size_t N>
Vector<T, N> operator *(T scalar, const Vector<T, N> &v)
{
    Vector<T, N> result;
    for (size_t i = 0; i < N; i++)
    {
        result.coeffs[i] = scalar * v.coeffs[i];
    }
    return result;
}

template <typename T, size_t N>
Vector<T, N> operator +(const Vector<T, N> &a, const Vector<T, N> &b)
{
    Vector<T, N> result;
    for (size_t i = 0; i < N; i++)
    {
        result.coeffs[i] = a.coeffs[i] + b.coeffs[i];
    }
    return result;
}

template <typename T, size_t N>
Vector<T, N> operator -(const Vector<T, N> &a, const Vector<T, N> &b)
{
    Vector<T, N> result;
    for (size_t i = 0; i < N; i++)
    {
        result.coeffs[i] = a.coeffs[i] - b.coeffs[i];
    }
    return result;
}

template <typename T, size_t N, size_t M>
Vector<T, N> operator *(const Matrix<T, N, M> &a, const Vector<T, N> &b)
{
    Vector<T, N> result;
    for (size_t i = 0; i < N; i++)
    {
        result.coeffs[i] = 0;
        for (size_t j = 0; j < M; j++)
        {
            result.coeffs[i] += a.coeffs[i][j] * b.coeffs[j];
        }
    }
    return result;
}

template <typename T, size_t N>
void operator *=(Vector<T, N> &v, T scalar)
{
    for (size_t i = 0; i < N; i++)
    {
        v.coeffs[i] *= scalar;
    }
}

template <typename T, size_t N>
void operator +=(Vector<T, N> &a, const Vector<T, N> &b)
{
    for (size_t i = 0; i < N; i++)
    {
        a.coeffs[i] += b.coeffs[i];
    }
}

template <typename T, size_t N>
void operator -=(Vector<T, N> &a, const Vector<T, N> &b)
{
    for (size_t i = 0; i < N; i++)
    {
        a.coeffs[i] -= b.coeffs[i];
    }
}

// Explicit instantiations
#define INSTANTIATE_VECTOR(type, n) \
    template struct Vector<type, n>; \
    template Vector<type, n> operator *(type scalar, const Vector<type, n> &v); \
    template Vector<type, n> operator +(const Vector<type, n> &a, const Vector<type, n> &b); \
    template Vector<type, n> operator -(const Vector<type, n> &a, const Vector<type, n> &b); \
    template void operator *=(Vector<type, n> &v, type scalar); \
    template void operator +=(Vector<type, n> &a, const Vector<type, n> &b); \
    template void operator -=(Vector<type, n> &a, const Vector<type, n> &b);
#define INSTANTIATE_MATRIX(type, n, m) \
    template struct Matrix<type, n, m>; \
    template Matrix<type, n, n> DiagonalMatrix(const Vector<type, n> &v); \
    template Vector<type, n> operator *(const Matrix<type, n, m> &a, const Vector<type, n> &b);

INSTANTIATE_VECTOR(float, 2);
INSTANTIATE_VECTOR(float, 3);
INSTANTIATE_VECTOR(float, 4);
INSTANTIATE_VECTOR(int, 2);
INSTANTIATE_VECTOR(int, 3);
INSTANTIATE_VECTOR(int, 4);
INSTANTIATE_VECTOR(size_t, 2);
INSTANTIATE_VECTOR(size_t, 3);
INSTANTIATE_VECTOR(size_t, 4);
INSTANTIATE_MATRIX(float, 2, 2);
INSTANTIATE_MATRIX(float, 3, 3);
INSTANTIATE_MATRIX(float, 4, 4);