#include "vector3.h"

#include "util.h"

#include <math.h>
#include <stdlib.h>

const vector3f vector3f_up = { 0.0f, 1.0f, 0.0f };
const vector3f vector3f_down = { 0.0f, -1.0f, 0.0f };
const vector3f vector3f_right = { 1.0f, 0.0f, 0.0f };
const vector3f vector3f_left = { -1.0f, 0.0f, 0.0f };
const vector3f vector3f_forward = { 0.0f, 0.0f, 1.0f };
const vector3f vector3f_backward = { 0.0f, 0.0f, -1.0f };
const vector3i vector3i_up = { 0, 1, 0 };
const vector3i vector3i_down = { 0, -1, 0 };
const vector3i vector3i_right = { 1, 0, 0 };
const vector3i vector3i_left = { -1, 0, 0 };
const vector3i vector3i_forward = { 0, 0, 1 };
const vector3i vector3i_backward = { 0, 0, -1 };

vector3f vector3f_zero()
{
	return vector3f_component(0.0f, 0.0f, 0.0f);
}

vector3f vector3f_scalar(float scalar)
{
	return vector3f_component(scalar, scalar, scalar);
}

vector3f vector3f_component(float x, float y, float z)
{
	vector3f ret;
	ret.x = x;
	ret.y = y;
	ret.z = z;
	return ret;
}

vector3f vector3f_vector3i(vector3i *vec)
{
	return vector3f_component((float)vec->x, (float)vec->y, (float)vec->z);
}

vector3f vector3f_add_scalar(const vector3f *left, const float right)
{
	vector3f ret = *left;
	ret.x += right;
	ret.y += right;
	ret.z += right;
	return ret;
}

vector3f vector3f_sub_scalar(const vector3f *left, const float right)
{
	return vector3f_add_scalar(left, -right);
}

vector3f vector3f_mult_scalar(const vector3f *left, const float right)
{
	vector3f ret = *left;
	ret.x *= right;
	ret.y *= right;
	ret.z *= right;
	return ret;
}

vector3f vector3f_div_scalar(const vector3f *left, const float right)
{
	vector3f ret = *left;
	ret.x /= right;
	ret.y /= right;
	ret.z /= right;
	return ret;
}

vector3f vector3f_add_vec(const vector3f *left, const vector3f *right)
{
	vector3f ret = *left;
	ret.x += right->x;
	ret.y += right->y;
	ret.z += right->z;
	return ret;
}

vector3f vector3f_sub_vec(const vector3f *left, const vector3f *right)
{
	vector3f ret = *left;
	ret.x -= right->x;
	ret.y -= right->y;
	ret.z -= right->z;
	return ret;
}

vector3f vector3f_mult_vec(const vector3f *left, const vector3f *right)
{
	vector3f ret = *left;
	ret.x *= right->x;
	ret.y *= right->y;
	ret.z *= right->z;
	return ret;
}

vector3f vector3f_div_vec(const vector3f *left, const vector3f *right)
{
	vector3f ret = *left;
	ret.x /= right->x;
	ret.y /= right->y;
	ret.z /= right->z;
	return ret;
}

float vector3f_dot(const vector3f *left, const vector3f *right)
{
	return left->x  *right->x + left->y  * right->y + left->z * right->z;
}

vector3f vector3f_cross(const vector3f *left, const vector3f *right)
{
	return vector3f_component(left->y * right->z - left->z * right->y,
							  left->z * right->x - left->x * right->z,
							  left->x * right->y - left->y * right->x);
}

float vector3f_magnitude(const vector3f *vec)
{
	return sqrtf(vec->x  * vec->x + vec->y * vec->y + +vec->z * vec->z);
}

vector3f vector3f_normalize(const vector3f *vec)
{
	float len = vector3f_magnitude(vec);

	if (len == 0.0f)
		return vector3f_zero();

	return vector3f_component(vec->x / len, vec->y / len, vec->z / len);
}

float vector3f_distance_squared(const vector3f *vec, const vector3f *other)
{
	float dx = vec->x - other->x;
	float dy = vec->y - other->y;
	float dz = vec->z - other->z;
	return dx * dx + dy * dy + dz * dz;
}

float vector3f_distance(const vector3f *vec, const vector3f *other)
{
	return sqrtf(vector3f_distance_squared(vec, other));
}

bool vector3f_is_greater(const vector3f *vec, const vector3f* other)
{
	return (vec->x > other->x) && (vec->y > other->y) && (vec->z > other->z);
}

bool vector3f_is_less(const vector3f *vec, const vector3f *other)
{
	return (vec->x < other->x) && (vec->y < other->y) && (vec->z < other->z);
}

bool vector3f_is_greater_or_equal(const vector3f *vec, const vector3f *other)
{
	return (vec->x >= other->x) && (vec->y >= other->y) && (vec->z >= other->z);
}

bool vector3f_is_less_or_equal(const vector3f *vec, const vector3f *other)
{
	return (vec->x <= other->x) && (vec->y <= other->y) && (vec->z <= other->z);
}

bool vector3f_is_equal(const vector3f *vec, const vector3f *other)
{
	return (vec->x == other->x) && (vec->y == other->y) && (vec->z == other->z);
}

vector3f vector3f_max(const vector3f *vec, const vector3f *other)
{
	vector3f ret;
	ret.x = math_maxf(vec->x, other->x);
	ret.y = math_maxf(vec->y, other->y);
	ret.z = math_maxf(vec->z, other->z);
	return ret;
}

vector3f vector3f_min(const vector3f *vec, const vector3f *other)
{
	vector3f ret;
	ret.x = math_minf(vec->x, other->x);
	ret.y = math_minf(vec->y, other->y);
	ret.z = math_minf(vec->z, other->z);
	return ret;
}

vector3f vector3f_clamp(const vector3f *vec, const vector3f *min, const vector3f *max)
{
	vector3f ret;
	ret.x = math_clampf(vec->x, min->x, max->x);
	ret.y = math_clampf(vec->y, min->y, max->y);
	ret.z = math_clampf(vec->z, min->z, max->z);
	return ret;
}

vector3f vector3f_lerp(const vector3f *a, const vector3f *b, float t)
{
	vector3f ret;
	ret.x = math_lerp(a->x, b->x, t);
	ret.y = math_lerp(a->y, b->y, t);
	ret.z = math_lerp(a->z, b->z, t);
	return ret;
}

vector3f vector3f_abs(const vector3f *vec)
{
	return vector3f_component(fabsf(vec->x), fabsf(vec->y), fabsf(vec->z));
}

vector3i vector3i_zero()
{
	return vector3i_component(0, 0, 0);
}

vector3i vector3i_scalar(int scalar)
{
	return vector3i_component(scalar, scalar, scalar);
}

vector3i vector3i_component(int x, int y, int z)
{
	vector3i ret;
	ret.x = x;
	ret.y = y;
	ret.z = z;
	return ret;
}

vector3i vector3i_vector3f(vector3f *vec)
{
	return vector3i_component((int)vec->x, (int)vec->y, (int)vec->z);
}

vector3i vector3i_add_scalar(const vector3i *left, const int right)
{
	vector3i ret = *left;
	ret.x += right;
	ret.y += right;
	ret.z += right;
	return ret;
}

vector3i vector3i_sub_scalar(const vector3i *left, const int right)
{
	return vector3i_add_scalar(left, -right);
}

vector3i vector3i_mult_scalar(const vector3i *left, const int right)
{
	vector3i ret = *left;
	ret.x *= right;
	ret.y *= right;
	ret.z *= right;
	return ret;
}

vector3i vector3i_div_scalar(const vector3i *left, const int right)
{
	vector3i ret = *left;
	ret.x /= right;
	ret.y /= right;
	ret.z /= right;
	return ret;
}

vector3i vector3i_add_vec(const vector3i *left, const vector3i *right)
{
	vector3i ret = *left;
	ret.x += right->x;
	ret.y += right->y;
	ret.z += right->z;
	return ret;
}

vector3i vector3i_sub_vec(const vector3i *left, const vector3i *right)
{
	vector3i ret = *left;
	ret.x -= right->x;
	ret.y -= right->y;
	ret.z -= right->z;
	return ret;
}

vector3i vector3i_mult_vec(const vector3i *left, const vector3i *right)
{
	vector3i ret = *left;
	ret.x *= right->x;
	ret.y *= right->y;
	ret.z *= right->z;
	return ret;
}

vector3i vector3i_div_vec(const vector3i *left, const vector3i *right)
{
	vector3i ret = *left;
	ret.x /= right->x;
	ret.y /= right->y;
	ret.z /= right->z;
	return ret;
}

int vector3i_dot(const vector3i *left, const vector3i *right)
{
	return left->x * right->x + left->y * right->y + left->z * right->z;
}

vector3i vector3i_cross(const vector3i *left, const vector3i *right)
{
	return vector3i_component(left->y * right->z - left->z * right->y,
		left->z * right->x - left->x * right->z,
		left->x * right->y - left->y * right->x);
}

float vector3i_magnitude(const vector3i *vec)
{
	return sqrtf((float)(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z));
}

float vector3i_distance_squared(const vector3i *vec, const vector3i *other)
{
	int dx = vec->x - other->x;
	int dy = vec->y - other->y;
	int dz = vec->z - other->z;
	return (float)(dx * dx + dy * dy + dz * dz);
}

float vector3i_distance(const vector3i *vec, const vector3i *other)
{
	return sqrtf(vector3i_distance_squared(vec, other));
}

bool vector3i_is_greater(const vector3i *vec, const vector3i *other)
{
	return (vec->x > other->x) && (vec->y > other->y) && (vec->z > other->z);
}

bool vector3i_is_less(const vector3i *vec, const vector3i *other)
{
	return (vec->x < other->x) && (vec->y < other->y) && (vec->z < other->z);
}

bool vector3i_is_greater_or_equal(const vector3i *vec, const vector3i *other)
{
	return (vec->x >= other->x) && (vec->y >= other->y) && (vec->z >= other->z);
}

bool vector3i_is_less_or_equal(const vector3i *vec, const vector3i *other)
{
	return (vec->x <= other->x) && (vec->y <= other->y) && (vec->z <= other->z);
}

bool vector3i_is_equal(const vector3i *vec, const vector3i *other)
{
	return (vec->x == other->x) && (vec->y == other->y) && (vec->z == other->z);
}

vector3i vector3i_max(const vector3i *vec, const vector3i *other)
{
	vector3i ret;
	ret.x = math_maxi(vec->x, other->x);
	ret.y = math_maxi(vec->y, other->y);
	ret.z = math_maxi(vec->z, other->z);
	return ret;
}

vector3i vector3i_min(const vector3i *vec, const vector3i *other)
{
	vector3i ret;
	ret.x = math_mini(vec->x, other->x);
	ret.y = math_mini(vec->y, other->y);
	ret.z = math_mini(vec->z, other->z);
	return ret;
}

vector3i vector3i_clamp(const vector3i *vec, const vector3i *min, const vector3i *max)
{
	vector3i ret;
	ret.x = math_clampi(vec->x, min->x, max->x);
	ret.y = math_clampi(vec->y, min->y, max->y);
	ret.z = math_clampi(vec->z, min->z, max->z);
	return ret;
}

vector3i vector3f_floor(const vector3f *vec)
{
	vector3i ret;
	ret.x = (int)floorf(vec->x);
	ret.y = (int)floorf(vec->y);
	ret.z = (int)floorf(vec->z);
	return ret;
}

vector3i vector3i_abs(const vector3i *vec)
{
	return vector3i_component(abs(vec->x), abs(vec->y), abs(vec->z));
}