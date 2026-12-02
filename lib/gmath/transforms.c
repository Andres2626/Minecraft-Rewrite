
#include "transforms.h"

#include <math.h>

matrix4f matrix4f_scale(const matrix4f* mat, const vector3f* vec)
{
	matrix4f ret = matrix4f_identity();
	ret.cols[0].x *= vec->x;
	ret.cols[1].y *= vec->y;
	ret.cols[2].z *= vec->z;
	return matrix4f_mult_mat(mat, &ret);
}

matrix4f matrix4f_translate(const matrix4f* mat, const vector3f* vec)
{
	matrix4f ret = matrix4f_identity();
	ret.cols[3].x = vec->x;
	ret.cols[3].y = vec->y;
	ret.cols[3].z = vec->z;
	return matrix4f_mult_mat(mat, &ret);
}

matrix4f matrix4f_rotate(const matrix4f* mat, const float angle, const vector3f* vec)
{
	vector3f u = vector3f_normalize(vec);
	vector3f z = vector3f_zero();
	if (vector3f_is_equal(&u, &z))
		return *mat;

	float c = cosf(angle);
	float s = sinf(angle);
	float t = 1.0f - c;

	matrix4f rot = matrix4f_identity();
	rot.elements[0][0] = t * u.x * u.x + c;
	rot.elements[0][1] = t * u.x * u.y + s * u.z;
	rot.elements[0][2] = t * u.x * u.z - s * u.y;
	rot.elements[0][3] = 0.0f;
	rot.elements[1][0] = t * u.x * u.y - s * u.z;
	rot.elements[1][1] = t * u.y * u.y + c;
	rot.elements[1][2] = t * u.y * u.z + s * u.x;
	rot.elements[1][3] = 0.0f;
	rot.elements[2][0] = t * u.x * u.z + s * u.y;
	rot.elements[2][1] = t * u.y * u.z - s * u.x;
	rot.elements[2][2] = t * u.z * u.z + c;
	rot.elements[2][3] = 0.0f;
	return matrix4f_mult_mat(mat, &rot);
}

matrix4f matrix4f_rotateX(const matrix4f* mat, const float angle)
{
	matrix4f rot = matrix4f_identity();
	float c = cosf(angle);
	float s = sinf(angle);
	rot.cols[1] = vector4f_component(0.0f, c, s, 0.0f);
	rot.cols[2] = vector4f_component(0.0f, -s, c, 0.0f);
	return matrix4f_mult_mat(mat, &rot);
}

matrix4f matrix4f_rotateY(const matrix4f* mat, const float angle)
{
	matrix4f rot = matrix4f_identity();
	float c = cosf(angle);
	float s = sinf(angle);
	rot.cols[0] = vector4f_component(c, 0.0f, -s, 0.0f);
	rot.cols[2] = vector4f_component(s, 0.0f, c, 0.0f);
	return matrix4f_mult_mat(mat, &rot);
}

matrix4f matrix4f_rotateZ(const matrix4f* mat, const float angle)
{
	matrix4f rot = matrix4f_identity();
	float c = cosf(angle);
	float s = sinf(angle);
	rot.cols[0] = vector4f_component(c, s, 0.0f, 0.0f);
	rot.cols[1] = vector4f_component(-s, c, 0.0f, 0.0f);
	return matrix4f_mult_mat(mat, &rot);
}

matrix4f matrix4f_lookAt_base(const vector3f* right, const vector3f* up, const vector3f* dir, const vector3f* pos)
{
	matrix4f mat = matrix4f_identity();
	mat.cols[0] = vector4f_component(right->x, up->x, dir->x, 0.0f);
	mat.cols[1] = vector4f_component(right->y, up->y, dir->y, 0.0f);
	mat.cols[2] = vector4f_component(right->z, up->z, dir->z, 0.0f);
	mat.cols[3] = vector4f_component(
		-vector3f_dot(right, pos),
		-vector3f_dot(up, pos),
		-vector3f_dot(dir, pos),
		1.0f
	);
	return mat;
}

matrix4f matrix4f_lookAt(const vector3f *pos, const vector3f *target, const vector3f *world_up)
{
	vector3f forward_raw = vector3f_sub_vec(target, pos);
	vector3f forward = vector3f_normalize(&forward_raw);
	vector3f dir = vector3f_mult_scalar(&forward, -1.0f);
	vector3f c = vector3f_cross(world_up, &dir);
	vector3f right = vector3f_normalize(&c);
	vector3f up = vector3f_cross(&dir, &right);
	return matrix4f_lookAt_base(&right, &up, &dir, pos);
}

matrix4f matrix4f_perspective(float fov, float aspect, float near, float far)
{
	matrix4f ret = matrix4f_zero();
	float tf = tanf(fov * 0.5f);
	ret.cols[0] = vector4f_component(1.0f / (tf * aspect), 0.0f, 0.0f, 0.0f);
	ret.cols[1] = vector4f_component(0.0f, 1.0f / tf, 0.0f, 0.0f);
	ret.cols[2] = vector4f_component(0.0f, 0.0f, -(far + near) / (far - near), -1.0f);
	ret.cols[3] = vector4f_component(0.0f, 0.0f, -(2.0f * far * near) / (far - near), 0.0f);
	return ret;
}

matrix4f matrix4f_ortho(float left, float right, float bottom, float top, float near, float far)
{
	matrix4f ret = matrix4f_identity();
	ret.cols[0] = vector4f_component(2.0f / (right - left), 0.0f, 0.0f, 0.0f);
	ret.cols[1] = vector4f_component(0.0f, 2.0f / (top - bottom), 0.0f, 0.0f);
	ret.cols[2] = vector4f_component(0.0f, 0.0f, -2.0f / (far - near), 0.0f);
	ret.cols[3] = vector4f_component(
		-(right + left) / (right - left),
		-(top + bottom) / (top - bottom),
		-(far + near) / (far - near),
		1.0f
	);
	return ret;
}