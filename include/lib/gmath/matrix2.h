#ifndef MC_MATH_MATRIX2
#define MC_MATH_MATRIX2

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "common.h"
#include "vector2.h"

typedef struct
{
    union
    {
        vector2f cols[2];
        float elements[2][2];
    };
} matrix2f;

matrix2f MC_MATH_API matrix2f_zero();
matrix2f MC_MATH_API matrix2f_identity();
matrix2f MC_MATH_API matrix2f_scalar(float scalar);
matrix2f MC_MATH_API matrix2f_vec2_component(const vector2f *c0, const vector2f *c1);
matrix2f MC_MATH_API matrix2f_add_scalar(const matrix2f *left, const float right);
matrix2f MC_MATH_API matrix2f_sub_scalar(const matrix2f *left, const float right);
matrix2f MC_MATH_API matrix2f_mult_scalar(const matrix2f *left, const float right);
matrix2f MC_MATH_API matrix2f_div_scalar(const matrix2f *left, const float right);
matrix2f MC_MATH_API matrix2f_add_mat(const matrix2f *left, const matrix2f *right);
matrix2f MC_MATH_API matrix2f_sub_mat(const matrix2f *left, const matrix2f *right);
matrix2f MC_MATH_API matrix2f_mult_mat(const matrix2f *left, const matrix2f *right);
matrix2f MC_MATH_API matrix2f_transpose(const matrix2f *mat);
float MC_MATH_API matrix2f_determinant(const matrix2f *mat);
bool MC_MATH_API matrix2f_invert(const matrix2f *mat, matrix2f *result);
bool MC_MATH_API matrix2f_is_equal(const matrix2f *mat, const matrix2f *other);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !MC_MATH_MATRIX2F */