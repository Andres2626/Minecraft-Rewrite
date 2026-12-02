
#ifndef MC_MATH_VECTOR2
#define MC_MATH_VECTOR2

#include "common.h"

#include <stdbool.h>

typedef struct
{
	float x;
	float y;
} vector2f;

typedef struct
{
	int x;
	int y;
} vector2i;

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

vector2f MC_MATH_API vector2f_zero(void);
vector2f MC_MATH_API vector2f_scalar(float scalar);
vector2f MC_MATH_API vector2f_component(float x, float y);
vector2f MC_MATH_API vector2f_vector2i(vector2i *vec);
vector2f MC_MATH_API vector2f_add_scalar(const vector2f *left, const float right);
vector2f MC_MATH_API vector2f_sub_scalar(const vector2f *left, const float right);
vector2f MC_MATH_API vector2f_mult_scalar(const vector2f *left, const float right);
vector2f MC_MATH_API vector2f_div_scalar(const vector2f *left, const float right);
vector2f MC_MATH_API vector2f_add_vec(const vector2f *left, const vector2f *right);
vector2f MC_MATH_API vector2f_sub_vec(const vector2f *left, const vector2f *right);
vector2f MC_MATH_API vector2f_mult_vec(const vector2f *left, const vector2f *right);
vector2f MC_MATH_API vector2f_div_vec(const vector2f *left, const vector2f *right);
float MC_MATH_API vector2f_dot(const vector2f *left, const vector2f *right);
float MC_MATH_API vector2f_magnitude(const vector2f *vec);
vector2f MC_MATH_API vector2f_normalize(const vector2f *vec);
float MC_MATH_API vector2f_distance_squared(const vector2f *vec, const vector2f *other);
float MC_MATH_API vector2f_distance(const vector2f *vec, const vector2f *other);
bool MC_MATH_API vector2f_is_equal(const vector2f *vec, const vector2f *other);
vector2f MC_MATH_API vector2f_max(const vector2f *vec, const vector2f *other);
vector2f MC_MATH_API vector2f_min(const vector2f *vec, const vector2f *other);
vector2f MC_MATH_API vector2f_clamp(const vector2f *vec, const vector2f *max, const vector2f *min);
vector2i MC_MATH_API vector2f_floor(const vector2f *vec);
vector2f MC_MATH_API vector2f_abs(const vector2f *vec);

vector2i MC_MATH_API vector2i_zero(void);
vector2i MC_MATH_API vector2i_scalar(int scalar);
vector2i MC_MATH_API vector2i_component(int x, int y);
vector2i MC_MATH_API vector2i_vector2f(vector2f *vec);
vector2i MC_MATH_API vector2i_add_scalar(const vector2i *left, const int right);
vector2i MC_MATH_API vector2i_sub_scalar(const vector2i *left, const int right);
vector2i MC_MATH_API vector2i_mult_scalar(const vector2i *left, const int right);
vector2i MC_MATH_API vector2i_div_scalar(const vector2i *left, const int right);
vector2i MC_MATH_API vector2i_add_vec(const vector2i *left, const vector2i *right);
vector2i MC_MATH_API vector2i_sub_vec(const vector2i *left, const vector2i *right);
vector2i MC_MATH_API vector2i_mult_vec(const vector2i *left, const vector2i *right);
vector2i MC_MATH_API vector2i_div_vec(const vector2i *left, const vector2i *right);
int MC_MATH_API vector2i_dot(const vector2i *left, const vector2i *right);
float MC_MATH_API vector2i_magnitude(const vector2i *vec);
float MC_MATH_API vector2i_distance_squared(const vector2i *vec, const vector2i *other);
float MC_MATH_API vector2i_distance(const vector2i *vec, const vector2i *other);
bool MC_MATH_API vector2i_is_equal(const vector2i *vec, const vector2i *other);
vector2i MC_MATH_API vector2i_max(const vector2i *vec, const vector2i *other);
vector2i MC_MATH_API vector2i_min(const vector2i *vec, const vector2i *other);
vector2i MC_MATH_API vector2i_clamp(const vector2i *vec, const vector2i *max, const vector2i *min);
vector2i MC_MATH_API vector2i_abs(const vector2i *vec);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !MC_MATH_VECTOR2F */
