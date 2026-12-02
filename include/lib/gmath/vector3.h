#ifndef MC_MATH_VECTOR3
#define MC_MATH_VECTOR3

#include "common.h"

#include <stdbool.h>

typedef struct
{
	float x;
	float y;
	float z;
} vector3f;

typedef struct
{
	int x;
	int y;
	int z;
} vector3i;

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

extern const vector3f vector3f_up;
extern const vector3f vector3f_down;
extern const vector3f vector3f_right;
extern const vector3f vector3f_left;
extern const vector3f vector3f_forward;
extern const vector3f vector3f_backward;
extern const vector3i vector3i_up;
extern const vector3i vector3i_down;
extern const vector3i vector3i_right;
extern const vector3i vector3i_left;
extern const vector3i vector3i_forward;
extern const vector3i vector3i_backward;

vector3f MC_MATH_API vector3f_zero(void);
vector3f MC_MATH_API vector3f_scalar(float scalar);
vector3f MC_MATH_API vector3f_component(float x, float y, float z);
vector3f MC_MATH_API vector3f_vector3i(vector3i *vec);
vector3f MC_MATH_API vector3f_add_scalar(const vector3f *left, const float right);
vector3f MC_MATH_API vector3f_sub_scalar(const vector3f *left, const float right);
vector3f MC_MATH_API vector3f_mult_scalar(const vector3f *left, const float right);
vector3f MC_MATH_API vector3f_div_scalar(const vector3f *left, const float right);
vector3f MC_MATH_API vector3f_add_vec(const vector3f *left, const vector3f *right);
vector3f MC_MATH_API vector3f_sub_vec(const vector3f *left, const vector3f *right);
vector3f MC_MATH_API vector3f_mult_vec(const vector3f *left, const vector3f *right);
vector3f MC_MATH_API vector3f_div_vec(const vector3f *left, const vector3f *right);
float MC_MATH_API vector3f_dot(const vector3f *left, const vector3f *right);
vector3f MC_MATH_API vector3f_cross(const vector3f *left, const vector3f *right);
float MC_MATH_API vector3f_magnitude(const vector3f *vec);
vector3f MC_MATH_API vector3f_normalize(const vector3f *vec);
float MC_MATH_API vector3f_distance_squared(const vector3f *vec, const vector3f *other);
float MC_MATH_API vector3f_distance(const vector3f *vec, const vector3f *other);
bool MC_MATH_API vector3f_is_greater(const vector3f *vec, const vector3f *other);
bool MC_MATH_API vector3f_is_less(const vector3f *vec, const vector3f *other);
bool MC_MATH_API vector3f_is_greater_or_equal(const vector3f *vec, const vector3f *other);
bool MC_MATH_API vector3f_is_less_or_equal(const vector3f *vec, const vector3f *other);
bool MC_MATH_API vector3f_is_equal(const vector3f *vec, const vector3f *other);
vector3f MC_MATH_API vector3f_max(const vector3f *vec, const vector3f *other);
vector3f MC_MATH_API vector3f_min(const vector3f *vec, const vector3f *other);
vector3f MC_MATH_API vector3f_clamp(const vector3f *vec, const vector3f *max, const vector3f *min);
vector3f MC_MATH_API vector3f_lerp(const vector3f *a, const vector3f *b, float t);
vector3i MC_MATH_API vector3f_floor(const vector3f* vec);
vector3f MC_MATH_API vector3f_abs(const vector3f *vec);

vector3i MC_MATH_API vector3i_zero(void);
vector3i MC_MATH_API vector3i_scalar(int scalar);
vector3i MC_MATH_API vector3i_component(int x, int y, int z);
vector3i MC_MATH_API vector3i_vector3f(vector3f *vec);
vector3i MC_MATH_API vector3i_add_scalar(const vector3i *left, const int right);
vector3i MC_MATH_API vector3i_sub_scalar(const vector3i *left, const int right);
vector3i MC_MATH_API vector3i_mult_scalar(const vector3i *left, const int right);
vector3i MC_MATH_API vector3i_div_scalar(const vector3i *left, const int right);
vector3i MC_MATH_API vector3i_add_vec(const vector3i *left, const vector3i *right);
vector3i MC_MATH_API vector3i_sub_vec(const vector3i *left, const vector3i *right);
vector3i MC_MATH_API vector3i_mult_vec(const vector3i *left, const vector3i *right);
vector3i MC_MATH_API vector3i_div_vec(const vector3i *left, const vector3i *right);
int MC_MATH_API vector3i_dot(const vector3i *left, const vector3i *right);
vector3i MC_MATH_API vector3i_cross(const vector3i *left, const vector3i *right);
float MC_MATH_API vector3i_magnitude(const vector3i *vec);
float MC_MATH_API vector3i_distance_squared(const vector3i *vec, const vector3i *other);
float MC_MATH_API vector3i_distance(const vector3i *vec, const vector3i *other);
bool MC_MATH_API vector3i_is_greater(const vector3i *vec, const vector3i *other);
bool MC_MATH_API vector3i_is_less(const vector3i *vec, const vector3i *other);
bool MC_MATH_API vector3i_is_greater_or_equal(const vector3i *vec, const vector3i *other);
bool MC_MATH_API vector3i_is_less_or_equal(const vector3i *vec, const vector3i *other);
bool MC_MATH_API vector3i_is_equal(const vector3i *vec, const vector3i *other);
vector3i MC_MATH_API vector3i_max(const vector3i *vec, const vector3i *other);
vector3i MC_MATH_API vector3i_min(const vector3i *vec, const vector3i *other);
vector3i MC_MATH_API vector3i_clamp(const vector3i *vec, const vector3i *max, const vector3i *min);
vector3i MC_MATH_API vector3i_abs(const vector3i *vec);


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !MC_MATH_VECTOR3 */