#include "vector4.h"

#include "util.h"
#include "vector3.h"

#include <math.h>
#include <stdlib.h>

vector4f vector4f_zero()
{
	return vector4f_component(0.0f, 0.0f, 0.0f, 0.0f);
}

vector4f vector4f_scalar(float scalar)
{
	return vector4f_component(scalar, scalar, scalar, scalar);
}

vector4f vector4f_component(float x, float y, float z, float w)
{
	vector4f ret;
	ret.x = x;
	ret.y = y;
	ret.z = z;
	ret.w = w;
	return ret;
}

vector4f vector4f_vector4i(vector4i *vec)
{
	return vector4f_component((float)vec->x, (float)vec->y, (float)vec->z, (float)vec->w);
}

vector4f vector4f_vec3(const vector3f *vec)
{
	return vector4f_component(vec->x, vec->y, vec->z, 0.0f);
}

vector4f vector4f_add_scalar(const vector4f *left, const float right)
{
	vector4f ret = *left;
	ret.x += right;
	ret.y += right;
	ret.z += right;
	ret.w += right;
	return ret;
}

vector4f vector4f_sub_scalar(const vector4f *left, const float right)
{
	return vector4f_add_scalar(left, -right);
}

vector4f vector4f_mult_scalar(const vector4f *left, const float right)
{
	vector4f ret = *left;
	ret.x *= right;
	ret.y *= right;
	ret.z *= right;
	ret.w *= right;
	return ret;
}

vector4f vector4f_div_scalar(const vector4f *left, const float right)
{
	vector4f ret = *left;
	ret.x /= right;
	ret.y /= right;
	ret.z /= right;
	ret.w /= right;
	return ret;
}

vector4f vector4f_add_vec(const vector4f *left, const vector4f *right)
{
	vector4f ret = *left;
	ret.x += right->x;
	ret.y += right->y;
	ret.z += right->z;
	ret.w += right->w;
	return ret;
}

vector4f vector4f_sub_vec(const vector4f *left, const vector4f *right)
{
	vector4f ret = *left;
	ret.x -= right->x;
	ret.y -= right->y;
	ret.z -= right->z;
	ret.w -= right->w;
	return ret;
}

vector4f vector4f_mult_vec(const vector4f *left, const vector4f *right)
{
	vector4f ret = *left;
	ret.x *= right->x;
	ret.y *= right->y;
	ret.z *= right->z;
	ret.w *= right->w;
	return ret;
}

vector4f vector4f_div_vec(const vector4f *left, const vector4f *right)
{
	vector4f ret = *left;
	ret.x /= right->x;
	ret.y /= right->y;
	ret.z /= right->z;
	ret.w /= right->w;
	return ret;
}

float vector4f_dot(const vector4f *left, const vector4f *right)
{
	return left->x * right->x + left->y * right->y + left->z * right->z + left->w * right->w;
}

float vector4f_magnitude(const vector4f *vec)
{
	return sqrtf(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z + vec->w * vec->w);
}

vector4f vector4f_normalize(const vector4f *vec)
{
	float len = vector4f_magnitude(vec);

	if (len == 0.0f)
		return vector4f_zero();

	return vector4f_component(vec->x / len, vec->y / len, vec->z / len, vec->w / len);
}

bool vector4f_is_greater(const vector4f *vec, const vector4f *other)
{
	return (vec->x > other->x) && (vec->y > other->y) && (vec->z > other->z) && (vec->w > other->w);
}

bool vector4f_is_less(const vector4f* vec, const vector4f* other)
{
	return (vec->x < other->x) && (vec->y < other->y) && (vec->z < other->z) && (vec->w < other->w);
}

bool vector4f_is_greater_or_equal(const vector4f *vec, const vector4f *other)
{
	return (vec->x >= other->x) && (vec->y >= other->y) && (vec->z >= other->z) && (vec->w >= other->w);
}

bool vector4f_is_less_or_equal(const vector4f *vec, const vector4f *other)
{
	return (vec->x <= other->x) && (vec->y <= other->y) && (vec->z <= other->z) && (vec->w <= other->w);
}

bool vector4f_is_equal(const vector4f *vec, const vector4f *other)
{
	return (vec->x == other->x) && (vec->y == other->y) && (vec->z == other->z) && (vec->w == other->w);
}

vector4f vector4f_max(const vector4f *vec, const vector4f *other)
{
	vector4f ret;
	ret.x = math_maxf(vec->x, other->x);
	ret.y = math_maxf(vec->y, other->y);
	ret.z = math_maxf(vec->z, other->z);
	ret.w = math_maxf(vec->w, other->w);
	return ret;
}

vector4f vector4f_min(const vector4f *vec, const vector4f *other)
{
	vector4f ret;
	ret.x = math_minf(vec->x, other->x);
	ret.y = math_minf(vec->y, other->y);
	ret.z = math_minf(vec->z, other->z);
	ret.w = math_minf(vec->w, other->w);
	return ret;
}

vector4f vector4f_clamp(const vector4f *vec, const vector4f *min, const vector4f *max)
{
	vector4f ret;
	ret.x = math_clampf(vec->x, min->x, max->x);
	ret.y = math_clampf(vec->y, min->y, max->y);
	ret.z = math_clampf(vec->z, min->z, max->z);
	ret.w = math_clampf(vec->w, min->w, max->w);
	return ret;
}

vector4f vector4f_lerp(const vector4f *a, const vector4f *b, float t)
{
	vector4f ret;
	ret.x = math_lerp(a->x, b->x, t);
	ret.y = math_lerp(a->y, b->y, t);
	ret.z = math_lerp(a->z, b->z, t);
	ret.w = math_lerp(a->w, b->w, t);
	return ret;
}

vector4f vector4f_abs(const vector4f *vec)
{
	return vector4f_component(fabsf(vec->x), fabsf(vec->y), fabsf(vec->z), fabsf(vec->w));
}

vector4i vector4i_zero()
{
	return vector4i_component(0, 0, 0, 0);
}

vector4i vector4i_scalar(int scalar)
{
	return vector4i_component(scalar, scalar, scalar, scalar);
}

vector4i vector4i_component(int x, int y, int z, int w)
{
	vector4i ret;
	ret.x = x;
	ret.y = y;
	ret.z = z;
	ret.w = w;
	return ret;
}

vector4i vector4i_vector4f(vector4f *vec)
{
	return vector4i_component((int)vec->x, (int)vec->y, (int)vec->z, (int)vec->w);
}

vector4i vector4i_vec3(const vector3i *vec)
{
	return vector4i_component(vec->x, vec->y, vec->z, 0);
}

vector4i vector4i_add_scalar(const vector4i *left, const int right)
{
	vector4i ret = *left;
	ret.x += right;
	ret.y += right;
	ret.z += right;
	ret.w += right;
	return ret;
}

vector4i vector4i_sub_scalar(const vector4i *left, const int right)
{
	return vector4i_add_scalar(left, -right);
}

vector4i vector4i_mult_scalar(const vector4i *left, const int right)
{
	vector4i ret = *left;
	ret.x *= right;
	ret.y *= right;
	ret.z *= right;
	ret.w *= right;
	return ret;
}

vector4i vector4i_div_scalar(const vector4i *left, const int right)
{
	vector4i ret = *left;
	ret.x /= right;
	ret.y /= right;
	ret.z /= right;
	ret.w /= right;
	return ret;
}

vector4i vector4i_add_vec(const vector4i *left, const vector4i *right)
{
	vector4i ret = *left;
	ret.x += right->x;
	ret.y += right->y;
	ret.z += right->z;
	ret.w += right->w;
	return ret;
}

vector4i vector4i_sub_vec(const vector4i *left, const vector4i *right)
{
	vector4i ret = *left;
	ret.x -= right->x;
	ret.y -= right->y;
	ret.z -= right->z;
	ret.w -= right->w;
	return ret;
}

vector4i vector4i_mult_vec(const vector4i *left, const vector4i *right)
{
	vector4i ret = *left;
	ret.x *= right->x;
	ret.y *= right->y;
	ret.z *= right->z;
	ret.w *= right->w;
	return ret;
}

vector4i vector4i_div_vec(const vector4i *left, const vector4i *right)
{
	vector4i ret = *left;
	ret.x /= right->x;
	ret.y /= right->y;
	ret.z /= right->z;
	ret.w /= right->w;
	return ret;
}

int vector4i_dot(const vector4i *left, const vector4i *right)
{
	return left->x * right->x + left->y * right->y + left->z * right->z + left->w * right->w;
}

float vector4i_magnitude(const vector4i *vec)
{
	return sqrtf((float)(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z + vec->w * vec->w));
}

bool vector4i_is_greater(const vector4i *vec, const vector4i *other)
{
	return (vec->x > other->x) && (vec->y > other->y) && (vec->z > other->z) && (vec->w > other->w);
}

bool vector4i_is_less(const vector4i *vec, const vector4i *other)
{
	return (vec->x < other->x) && (vec->y < other->y) && (vec->z < other->z) && (vec->w < other->w);
}

bool vector4i_is_greater_or_equal(const vector4i *vec, const vector4i *other)
{
	return (vec->x >= other->x) && (vec->y >= other->y) && (vec->z >= other->z) && (vec->w >= other->w);
}

bool vector4i_is_less_or_equal(const vector4i *vec, const vector4i *other)
{
	return (vec->x <= other->x) && (vec->y <= other->y) && (vec->z <= other->z) && (vec->w <= other->w);
}

bool vector4i_is_equal(const vector4i *vec, const vector4i *other)
{
	return (vec->x == other->x) && (vec->y == other->y) && (vec->z == other->z) && (vec->w == other->w);
}

vector4i vector4i_max(const vector4i *vec, const vector4i *other)
{
	vector4i ret;
	ret.x = math_maxi(vec->x, other->x);
	ret.y = math_maxi(vec->y, other->y);
	ret.z = math_maxi(vec->z, other->z);
	ret.w = math_maxi(vec->w, other->w);
	return ret;
}

vector4i vector4i_min(const vector4i *vec, const vector4i *other)
{
	vector4i ret;
	ret.x = math_mini(vec->x, other->x);
	ret.y = math_mini(vec->y, other->y);
	ret.z = math_mini(vec->z, other->z);
	ret.w = math_mini(vec->w, other->w);
	return ret;
}

vector4i vector4i_clamp(const vector4i *vec, const vector4i *min, const vector4i *max)
{
	vector4i ret;
	ret.x = math_clampi(vec->x, min->x, max->x);
	ret.y = math_clampi(vec->y, min->y, max->y);
	ret.z = math_clampi(vec->z, min->z, max->z);
	ret.w = math_clampi(vec->w, min->w, max->w);
	return ret;
}

vector4i vector4f_floor(const vector4f *vec)
{
	vector4i ret;
	ret.x = (int)floorf(vec->x);
	ret.y = (int)floorf(vec->y);
	ret.z = (int)floorf(vec->z);
	ret.w = (int)floorf(vec->w);
	return ret;
}

vector4i vector4i_abs(const vector4i *vec)
{
	return vector4i_component(abs(vec->x), abs(vec->y), abs(vec->z), abs(vec->w));
}
