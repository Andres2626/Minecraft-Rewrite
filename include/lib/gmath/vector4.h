#ifndef MC_MATH_VECTOR4
#define MC_MATH_VECTOR4

#include "common.h"
#include "vector3.h"

#include <stdbool.h>

typedef struct
{
	float x;
	float y;
	float z;
	float w;
} vector4f;

typedef struct
{
	int x;
	int y;
	int z;
	int w;
} vector4i;

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

vector4f MC_MATH_API vector4f_zero(void);
vector4f MC_MATH_API vector4f_scalar(float scalar);
vector4f MC_MATH_API vector4f_component(float x, float y, float z, float w);
vector4f MC_MATH_API vector4f_vector4i(vector4i *vec);
vector4f MC_MATH_API vector4f_vec3(const vector3f *vec);
vector4f MC_MATH_API vector4f_add_scalar(const vector4f *left, const float right);
vector4f MC_MATH_API vector4f_sub_scalar(const vector4f *left, const float right);
vector4f MC_MATH_API vector4f_mult_scalar(const vector4f *left, const float right);
vector4f MC_MATH_API vector4f_div_scalar(const vector4f *left, const float right);
vector4f MC_MATH_API vector4f_add_vec(const vector4f *left, const vector4f *right);
vector4f MC_MATH_API vector4f_sub_vec(const vector4f *left, const vector4f *right);
vector4f MC_MATH_API vector4f_mult_vec(const vector4f *left, const vector4f *right);
vector4f MC_MATH_API vector4f_div_vec(const vector4f *left, const vector4f *right);
float MC_MATH_API vector4f_dot(const vector4f *left, const vector4f *right);
float MC_MATH_API vector4f_magnitude(const vector4f *vec);
vector4f MC_MATH_API vector4f_normalize(const vector4f *vec);
bool MC_MATH_API vector4f_is_greater(const vector4f *vec, const vector4f *other);
bool MC_MATH_API vector4f_is_less(const vector4f *vec, const vector4f *other);
bool MC_MATH_API vector4f_is_greater_or_equal(const vector4f *vec, const vector4f *other);
bool MC_MATH_API vector4f_is_less_or_equal(const vector4f *vec, const vector4f *other);
bool MC_MATH_API vector4f_is_equal(const vector4f *vec, const vector4f *other);
vector4f MC_MATH_API vector4f_max(const vector4f *vec, const vector4f *other);
vector4f MC_MATH_API vector4f_min(const vector4f *vec, const vector4f *other);
vector4f MC_MATH_API vector4f_clamp(const vector4f *vec, const vector4f *max, const vector4f *min);
vector4f MC_MATH_API vector4f_abs(const vector4f *vec);

vector4i MC_MATH_API vector4i_zero(void);
vector4i MC_MATH_API vector4i_scalar(int scalar);
vector4i MC_MATH_API vector4i_component(int x, int y, int z, int w);
vector4i MC_MATH_API vector4i_vector4f(vector4f *vec);
vector4i MC_MATH_API vector4i_vec3(const vector3i *vec);
vector4i MC_MATH_API vector4i_add_scalar(const vector4i *left, const int right);
vector4i MC_MATH_API vector4i_sub_scalar(const vector4i *left, const int right);
vector4i MC_MATH_API vector4i_mult_scalar(const vector4i *left, const int right);
vector4i MC_MATH_API vector4i_div_scalar(const vector4i *left, const int right);
vector4i MC_MATH_API vector4i_add_vec(const vector4i *left, const vector4i *right);
vector4i MC_MATH_API vector4i_sub_vec(const vector4i *left, const vector4i *right);
vector4i MC_MATH_API vector4i_mult_vec(const vector4i *left, const vector4i *right);
vector4i MC_MATH_API vector4i_div_vec(const vector4i *left, const vector4i *right);
int MC_MATH_API vector4i_dot(const vector4i *left, const vector4i *right);
float MC_MATH_API vector4i_magnitude(const vector4i *vec);
bool MC_MATH_API vector4i_is_greater(const vector4i *vec, const vector4i *other);
bool MC_MATH_API vector4i_is_less(const vector4i *vec, const vector4i *other);
bool MC_MATH_API vector4i_is_greater_or_equal(const vector4i *vec, const vector4i *other);
bool MC_MATH_API vector4i_is_less_or_equal(const vector4i *vec, const vector4i *other);
bool MC_MATH_API vector4i_is_equal(const vector4i *vec, const vector4i *other);
vector4i MC_MATH_API vector4i_max(const vector4i *vec, const vector4i *other);
vector4i MC_MATH_API vector4i_min(const vector4i *vec, const vector4i *other);
vector4i MC_MATH_API vector4i_clamp(const vector4i *vec, const vector4i *max, const vector4i *min);
vector4i MC_MATH_API vector4f_floor(const vector4f *vec);
vector4i MC_MATH_API vector4i_abs(const vector4i *vec);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !MC_MATH_VECTOR4 */
