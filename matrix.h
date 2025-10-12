#pragma once

#include <array>

template <typename T, size_t N, size_t M>
using array_2d = std::array<std::array<T, M>, N>;

template <typename T, size_t N>
struct Vector
{
    std::array<T, N> coeffs;
    const T &operator ()(size_t i) const;
    T &operator ()(size_t i);

    static Vector<T, N> Zeros()
    {
        Vector<T, N> result;
        result.coeffs = {};
        return result;
    }

    template <typename U> Vector<U, N> cast() const
    {
        return Vector<U, N>{};
    }
};

template <typename T, size_t N, size_t M>
struct Matrix
{
    array_2d<T, N, M> coeffs;
    const T & operator ()(size_t i, size_t j) const;
    T & operator ()(size_t i, size_t j);

    static Matrix<T, N, M> Zeros()
    {
        return Matrix<T, N, M>{};
    }

    static Matrix <T, N, M> Identity()
    {
        Matrix<T, N, M> result{};
        for (size_t i = 0; i < N; i++)
        {
            result(i, i) = 1;
        }
        return result;
    }

    template <typename U> Matrix<U, N, M> cast() const
    {
        Matrix<U, N, M> result;
        for (size_t i = 0; i < N; i++)
        for (size_t j = 0; j < M; j++)
        {
            result.coeffs[i][j] = static_cast<U>(coeffs[i][j]);
        }
        return result;
    }
};

template <typename T, size_t N>
Matrix<T, N, N> DiagonalMatrix(const Vector<T, N> &v);

template <typename T, size_t N>
Vector<T, N> operator *(T scalar, const Vector<T, N> &v);

template <typename T, size_t N>
Vector<T, N> operator +(const Vector<T, N> &a, const Vector<T, N> &b);

template <typename T, size_t N>
Vector<T, N> operator -(const Vector<T, N> &a, const Vector<T, N> &b);

template <typename T, size_t N, size_t M>
Vector<T, N> operator *(const Matrix<T, N, M> &a, const Vector<T, N> &b);

template <typename T, size_t N>
void operator *=(Vector<T, N> &v, T scalar);

template <typename T, size_t N>
void operator +=(Vector<T, N> &a, const Vector<T, N> &b);

template <typename T, size_t N>
void operator -=(Vector<T, N> &a, const Vector<T, N> &b);
