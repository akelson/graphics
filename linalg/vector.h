#ifndef LINALG_VECTOR_H
#define LINALG_VECTOR_H

#include <array>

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
        Vector<U, N> result;
        std::copy(coeffs.begin(), coeffs.end(), result.coeffs.begin());
        return result;
    }
};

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

template <typename T, size_t N>
Vector<T, N> operator *(T scalar, const Vector<T, N> &v);

template <typename T, size_t N>
Vector<T, N> operator +(const Vector<T, N> &a, const Vector<T, N> &b);

template <typename T, size_t N>
Vector<T, N> operator -(const Vector<T, N> &a, const Vector<T, N> &b);

template <typename T, size_t N>
void operator *=(Vector<T, N> &v, T scalar);

template <typename T, size_t N>
void operator +=(Vector<T, N> &a, const Vector<T, N> &b);

template <typename T, size_t N>
void operator -=(Vector<T, N> &a, const Vector<T, N> &b);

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

#endif // LINALG_VECTOR_H