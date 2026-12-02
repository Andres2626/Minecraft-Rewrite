#include "vector2.h"

#include "util.h"

#include <math.h>
#include <stdlib.h>

vector2f vector2f_zero()
{
	return vector2f_component(0.0f, 0.0f);
}

vector2f vector2f_scalar(float scalar)
{
	return vector2f_component(scalar, scalar);
}

vector2f vector2f_component(float x, float y)
{
	vector2f ret;
	ret.x = x;
	ret.y = y;
	return ret;
}

vector2f vector2f_vector2i(vector2i *vec)
{
	return vector2f_component((float)vec->x, (float)vec->y);
}

vector2f vector2f_add_scalar(const vector2f *left, const float right)
{
	vector2f ret = *left;
	ret.x += right;
	ret.y += right;
	return ret;
}

vector2f vector2f_sub_scalar(const vector2f *left, const float right)
{
	return vector2f_add_scalar(left, -right);
}

vector2f vector2f_mult_scalar(const vector2f *left, const float right)
{
	vector2f ret = *left;
	ret.x *= right;
	ret.y *= right;
	return ret;
}

vector2f vector2f_div_scalar(const vector2f *left, const float right)
{
	vector2f ret = *left;
	ret.x /= right;
	ret.y /= right;
	return ret;
}

vector2f vector2f_add_vec(const vector2f *left, const vector2f *right)
{
	vector2f ret = *left;
	ret.x += right->x;
	ret.y += right->y;
	return ret;
}

vector2f vector2f_sub_vec(const vector2f *left, const vector2f *right)
{
	vector2f ret = *left;
	ret.x -= right->x;
	ret.y -= right->y;
	return ret;
}

vector2f vector2f_mult_vec(const vector2f *left, const vector2f *right)
{
	vector2f ret = *left;
	ret.x *= right->x;
	ret.y *= right->y;
	return ret;
}

vector2f vector2f_div_vec(const vector2f *left, const vector2f *right)
{
	vector2f ret = *left;
	ret.x /= right->x;
	ret.y /= right->y;
	return ret;
}

float vector2f_dot(const vector2f *left, const vector2f *right)
{
	return left->x * right->x + left->y * right->y;
}

float vector2f_magnitude(const vector2f *vec)
{
	return (float)sqrtf(vec->x * vec->x + vec->y * vec->y);
}

vector2f vector2f_normalize(const vector2f *vec)
{
	float len = vector2f_magnitude(vec);

	if (len == 0.0f)
		return vector2f_zero();

	return vector2f_component(vec->x / len, vec->y / len);
}

float vector2f_distance_squared(const vector2f *vec, const vector2f *other)
{
	float dx = vec->x - other->x;
	float dy = vec->y - other->y;
	return dx * dx + dy * dy;
}

float vector2f_distance(const vector2f *vec, const vector2f *other)
{
	return sqrtf(vector2f_distance_squared(vec, other));
}

bool vector2f_is_greater(const vector2f *vec, const vector2f *other)
{
	return (vec->x > other->x) && (vec->y > other->y);
}

bool vector2f_is_less(const vector2f *vec, const vector2f *other)
{
	return (vec->x < other->x) && (vec->y < other->y);
}

bool vector2f_is_greater_or_equal(const vector2f *vec, const vector2f *other)
{
	return (vec->x >= other->x) && (vec->y >= other->y);
}

bool vector2f_is_less_or_equal(const vector2f *vec, const vector2f *other)
{
	return (vec->x <= other->x) && (vec->y <= other->y);
}

bool vector2f_is_equal(const vector2f *vec, const vector2f *other)
{
	return (vec->x == other->x) && (vec->y == other->y);
}

vector2f vector2f_max(const vector2f *vec, const vector2f *other)
{
	vector2f ret;
	ret.x = math_maxf(vec->x, other->x);
	ret.y = math_maxf(vec->y, other->y);
	return ret;
}

vector2f vector2f_min(const vector2f *vec, const vector2f *other)
{
	vector2f ret;
	ret.x = math_minf(vec->x, other->x);
	ret.y = math_minf(vec->y, other->y);
	return ret;
}

vector2f vector2f_clamp(const vector2f *vec, const vector2f *min, const vector2f* max)
{
	vector2f ret;
	ret.x = math_clampf(vec->x, min->x, max->x);
	ret.y = math_clampf(vec->y, min->y, max->y);
	return ret;
}

vector2f vector2f_lerp(const vector2f *a, const vector2f *b, float t)
{
	vector2f ret;
	ret.x = math_lerp(a->x, b->x, t);
	ret.y = math_lerp(a->y, b->y, t);
	return ret;
}

vector2f vector2f_abs(const vector2f *vec)
{
	return vector2f_component(fabsf(vec->x), fabsf(vec->y));
}

vector2i vector2i_zero()
{
	return vector2i_component(0, 0);
}

vector2i vector2i_scalar(int scalar)
{
	return vector2i_component(scalar, scalar);
}

vector2i vector2i_component(int x, int y)
{
	vector2i ret;
	ret.x = x;
	ret.y = y;
	return ret;
}

vector2i vector2i_vector2f(vector2f *vec)
{
	return vector2i_component((int)vec->x, (int)vec->y);
}

vector2i vector2i_add_scalar(const vector2i *left, const int right)
{
	vector2i ret = *left;
	ret.x += right;
	ret.y += right;
	return ret;
}

vector2i vector2i_sub_scalar(const vector2i *left, const int right)
{
	return vector2i_add_scalar(left, -right);
}

vector2i vector2i_mult_scalar(const vector2i *left, const int right)
{
	vector2i ret = *left;
	ret.x *= right;
	ret.y *= right;
	return ret;
}

vector2i vector2i_div_scalar(const vector2i *left, const int right)
{
	vector2i ret = *left;
	ret.x /= right;
	ret.y /= right;
	return ret;
}

vector2i vector2i_add_vec(const vector2i *left, const vector2i *right)
{
	vector2i ret = *left;
	ret.x += right->x;
	ret.y += right->y;
	return ret;
}

vector2i vector2i_sub_vec(const vector2i *left, const vector2i *right)
{
	vector2i ret = *left;
	ret.x -= right->x;
	ret.y -= right->y;
	return ret;
}

vector2i vector2i_mult_vec(const vector2i *left, const vector2i *right)
{
	vector2i ret = *left;
	ret.x *= right->x;
	ret.y *= right->y;
	return ret;
}

vector2i vector2i_div_vec(const vector2i *left, const vector2i *right)
{
	vector2i ret = *left;
	ret.x /= right->x;
	ret.y /= right->y;
	return ret;
}

int vector2i_dot(const vector2i *left, const vector2i *right)
{
	return left->x * right->x + left->y * right->y;
}

float vector2i_magnitude(const vector2i *vec)
{
	return sqrtf((float)(vec->x * vec->x + vec->y * vec->y));
}

float vector2i_distance_squared(const vector2i *vec, const vector2i *other)
{
	float dx = (float)(vec->x - other->x);
	float dy = (float)(vec->y - other->y);
	return dx * dx + dy * dy;
}

float vector2i_distance(const vector2i *vec, const vector2i *other)
{
	return sqrtf(vector2i_distance_squared(vec, other));
}

bool vector2i_is_greater(const vector2i *vec, const vector2i *other)
{
	return (vec->x > other->x) && (vec->y > other->y);
}

bool vector2i_is_less(const vector2i *vec, const vector2i *other)
{
	return (vec->x < other->x) && (vec->y < other->y);
}

bool vector2i_is_greater_or_equal(const vector2i *vec, const vector2i *other)
{
	return (vec->x >= other->x) && (vec->y >= other->y);
}

bool vector2i_is_less_or_equal(const vector2i *vec, const vector2i *other)
{
	return (vec->x <= other->x) && (vec->y <= other->y);
}

bool vector2i_is_equal(const vector2i *vec, const vector2i *other)
{
	return (vec->x == other->x) && (vec->y == other->y);
}

vector2i vector2i_max(const vector2i *vec, const vector2i *other)
{
	vector2i ret;
	ret.x = math_maxi(vec->x, other->x);
	ret.y = math_maxi(vec->y, other->y);
	return ret;
}

vector2i vector2i_min(const vector2i *vec, const vector2i *other)
{
	vector2i ret;
	ret.x = math_mini(vec->x, other->x);
	ret.y = math_mini(vec->y, other->y);
	return ret;
}

vector2i vector2i_clamp(const vector2i *vec, const vector2i *min, const vector2i *max)
{
	vector2i ret;
	ret.x = math_clampi(vec->x, min->x, max->x);
	ret.y = math_clampi(vec->y, min->y, max->y);
	return ret;
}

vector2i vector2f_floor(const vector2f *vec)
{
	vector2i ret;
	ret.x = (int)floorf(vec->x);
	ret.y = (int)floorf(vec->y);
	return ret;
}

vector2i vector2i_abs(const vector2i *vec)
{
	return vector2i_component(abs(vec->x), abs(vec->y));
}