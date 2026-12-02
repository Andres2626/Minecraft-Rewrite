#ifndef MC_MATH_TRANSFORMS
#define MC_MATH_TRANSFORMS

#include "common.h"
#include "matrix4.h"
#include "vector3.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

matrix4f MC_MATH_API matrix4f_scale(const matrix4f *mat, const vector3f *vec);
matrix4f MC_MATH_API matrix4f_translate(const matrix4f *mat, const vector3f *vec);
matrix4f MC_MATH_API matrix4f_rotate(const matrix4f *mat, const float angle, const vector3f *vec);
matrix4f MC_MATH_API matrix4f_rotateX(const matrix4f *mat, const float angle);
matrix4f MC_MATH_API matrix4f_rotateY(const matrix4f *mat, const float angle);
matrix4f MC_MATH_API matrix4f_rotateZ(const matrix4f *mat, const float angle);
matrix4f MC_MATH_API matrix4f_lookAt(const vector3f *pos, const vector3f *target, const vector3f *world_up);
matrix4f MC_MATH_API matrix4f_perspective(float fov, float aspect, float near, float far);
matrix4f MC_MATH_API matrix4f_ortho(float left, float right, float bottom, float top, float near, float far);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* MC_MATH_TRANSFORMS */