#ifndef MC_MATH_MATRIX4
#define MC_MATH_MATRIX4

#include "common.h"
#include "vector4.h"

typedef struct
{
    union
    {
        vector4f cols[4];
        float elements[4][4];
    };
} matrix4f;

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

matrix4f MC_MATH_API matrix4f_zero();
matrix4f MC_MATH_API matrix4f_identity();
matrix4f MC_MATH_API matrix4f_scalar(float scalar);
matrix4f MC_MATH_API matrix4f_vec4_component(const vector4f *c0, const vector4f *c1, const vector4f *c2, const vector4f *c3);
matrix4f MC_MATH_API matrix4f_add_scalar(const matrix4f *left, const float right);
matrix4f MC_MATH_API matrix4f_sub_scalar(const matrix4f *left, const float right);
matrix4f MC_MATH_API matrix4f_mult_scalar(const matrix4f *left, const float right);
matrix4f MC_MATH_API matrix4f_div_scalar(const matrix4f *left, const float right);
matrix4f MC_MATH_API matrix4f_add_mat(const matrix4f *left, const matrix4f *right);
matrix4f MC_MATH_API matrix4f_sub_mat(const matrix4f *left, const matrix4f *right);
matrix4f MC_MATH_API matrix4f_mult_mat(const matrix4f *left, const matrix4f *right);
matrix4f MC_MATH_API matrix4f_transpose(const matrix4f *mat);
float MC_MATH_API matrix4f_determinant(const matrix4f *mat);
bool MC_MATH_API matrix4f_invert(const matrix4f *mat, matrix4f *result);
bool MC_MATH_API matrix4f_is_equal(const matrix4f *mat, const matrix4f *other);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MC_MATH_MATRIX4 */
