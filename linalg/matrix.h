#pragma once

#include <array>
#include "linalg/vector.h"

template <typename T, size_t N, size_t M>
using array_2d = std::array<std::array<T, M>, N>;

template <typename T, size_t N, size_t M>
struct Matrix
{
    Matrix(std::initializer_list<std::array<T, M>> init)
    {
        size_t i = 0;
        for (const auto &row : init)
        {
            coeffs[i] = row;
            i++;
        }
    }

    const T & operator ()(size_t i, size_t j) const;
    T & operator ()(size_t i, size_t j);

    static Matrix<T, N, M> Zeros()
    {
        Matrix<T, N, M> zeros{};
        std::fill(zeros.coeffs.begin(), zeros.coeffs.end(), std::array<T, M>{});
        return zeros;
    }

    static Matrix <T, N, M> Identity()
    {
        Matrix<T, N, M> result = Matrix<T, N, M>::Zeros();
        for (size_t i = 0; i < N; i++)
        {
            result(i, i) = 1;
        }
        return result;
    }

    template <typename U> Matrix<U, N, M> cast() const
    {
        Matrix<U, N, M> result{};
        for (size_t i = 0; i < N; i++)
        for (size_t j = 0; j < M; j++)
        {
            result.coeffs[i][j] = static_cast<U>(coeffs[i][j]);
        }
        return result;
    }

    array_2d<T, N, M> coeffs;
};

template <typename T, size_t N>
Matrix<T, N, N> DiagonalMatrix(const Vector<T, N> &v);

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

template <typename T, size_t N, size_t M>
Vector<T, N> operator *(const Matrix<T, N, M> &a, const Vector<T, N> &b);

template <typename T, size_t N, size_t M>
Matrix<T, N, M> operator *(T scalar, const Matrix<T, N, M> &m)
{
    Matrix<T, N, M> result{};
    for (size_t i = 0; i < N; i++)
    for (size_t j = 0; j < M; j++)
    {
        result.coeffs[i][j] = scalar * m.coeffs[i][j];
    }
    return result;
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
