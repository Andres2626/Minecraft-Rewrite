#ifndef MC_MATH_MATRIX3
#define MC_MATH_MATRIX3

#include "common.h"
#include "vector3.h"

typedef struct
{
    union
    {
        vector3f cols[3];
        float elements[3][3];
    };
} matrix3f;

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

matrix3f MC_MATH_API matrix3f_zero();
matrix3f MC_MATH_API matrix3f_identity();
matrix3f MC_MATH_API matrix3f_scalar(float scalar);
matrix3f MC_MATH_API matrix3f_vec3_component(const vector3f *c0, const vector3f *c1, const vector3f *c2);
matrix3f MC_MATH_API matrix3f_add_scalar(const matrix3f *left, const float right);
matrix3f MC_MATH_API matrix3f_sub_scalar(const matrix3f *left, const float right);
matrix3f MC_MATH_API matrix3f_mult_scalar(const matrix3f *left, const float right);
matrix3f MC_MATH_API matrix3f_div_scalar(const matrix3f *left, const float right);
matrix3f MC_MATH_API matrix3f_add_mat(const matrix3f *left, const matrix3f *right);
matrix3f MC_MATH_API matrix3f_sub_mat(const matrix3f *left, const matrix3f *right);
matrix3f MC_MATH_API matrix3f_mult_mat(const matrix3f *left, const matrix3f *right);
matrix3f MC_MATH_API matrix3f_transpose(const matrix3f *mat);
float MC_MATH_API matrix3f_determinant(const matrix3f *mat);
bool MC_MATH_API matrix3f_invert(const matrix3f *mat, matrix3f *result);
bool MC_MATH_API matrix3f_is_equal(const matrix3f *mat, const matrix3f *other);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif