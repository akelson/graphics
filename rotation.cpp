#include "matrix.h"
#include "rotation.h"

template <typename T>
Matrix<T, 2, 2> rotation_matrix(float theta)
{
    const float c = cos(theta);
    const float s = sin(theta);
    return
    {
        {{
            { c, -s },
            { s,  c }
        }}
    };
}

// Written by AI. Needs review. (Even this comment was written by AI. Yikes.)
template <typename T>
Matrix<T, 3, 3> rotation_matrix_from_euler(float alpha, float beta, float gamma, bool intrinsic)
{
    const float c1 = cos(alpha);
    const float s1 = sin(alpha);
    const float c2 = cos(beta);
    const float s2 = sin(beta);
    const float c3 = cos(gamma);
    const float s3 = sin(gamma);

    if (intrinsic)
    {
        return
        {
            {{
                { c2*c3,               -c2*s3,              s2     },
                { c1*s3 + s1*s2*c3,   c1*c3 - s1*s2*s3,  -s1*c2 },
                { s1*s3 - c1*s2*c3,   s1*c3 + c1*s2*s3,   c1*c2 }
            }}
        };
    }
    else
    {
        return
        {
            {{
                { c2*c3,               s1*s2*c3 - c1*s3,   c1*s2*c3 + s1*s3 },
                { c2*s3,               s1*s2*s3 + c1*c3,   c1*s2*s3 - s1*c3 },
                { -s2,                 s1*c2,               c1*c2           }
            }}
        };
    }
}

#define INSTANTIATE(T) \
    template Matrix<T, 2, 2> rotation_matrix(float theta); \
    template Matrix<T, 3, 3> rotation_matrix_from_euler(float alpha, float beta, float gamma, bool intrinsic);

INSTANTIATE(float);