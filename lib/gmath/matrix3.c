
#include "matrix3.h"

matrix3f matrix3f_zero()
{
	return matrix3f_scalar(0.0f);
}

matrix3f matrix3f_identity()
{
	return matrix3f_scalar(1.0f);
}

matrix3f matrix3f_scalar(float scalar)
{
	vector3f r0 = vector3f_component(scalar, 0.0f, 0.0f);
	vector3f r1 = vector3f_component(0.0f, scalar, 0.0f);
	vector3f r2 = vector3f_component(0.0f, 0.0f, scalar);
	return matrix3f_vec3_component(&r0, &r1, &r2);
}

matrix3f matrix3f_vec3_component(const vector3f *c0, const vector3f *c1, const vector3f *c2)
{
	matrix3f ret;
	ret.cols[0] = *c0;
	ret.cols[1] = *c1;
	ret.cols[2] = *c2;
	return ret;
}

matrix3f matrix3f_add_scalar(const matrix3f *left, const float right)
{
	matrix3f ret = *left;
	ret.cols[0] = vector3f_add_scalar(&ret.cols[0], right);
	ret.cols[1] = vector3f_add_scalar(&ret.cols[1], right);
	ret.cols[2] = vector3f_add_scalar(&ret.cols[2], right);
	return ret;
}

matrix3f matrix3f_sub_scalar(const matrix3f *left, const float right)
{
	return matrix3f_add_scalar(left, -right);
}

matrix3f matrix3f_mult_scalar(const matrix3f *left, const float right)
{
	matrix3f ret = *left;
	ret.cols[0] = vector3f_mult_scalar(&ret.cols[0], right);
	ret.cols[1] = vector3f_mult_scalar(&ret.cols[1], right);
	ret.cols[2] = vector3f_mult_scalar(&ret.cols[2], right);
	return ret;
}

matrix3f matrix3f_div_scalar(const matrix3f *left, const float right)
{
	return matrix3f_mult_scalar(left, 1.0f / right);
}

matrix3f matrix3f_add_mat(const matrix3f *left, const matrix3f *right)
{
	matrix3f ret = *left;
	ret.cols[0] = vector3f_add_vec(&ret.cols[0], &right->cols[0]);
	ret.cols[1] = vector3f_add_vec(&ret.cols[1], &right->cols[1]);
	ret.cols[2] = vector3f_add_vec(&ret.cols[2], &right->cols[2]);
	return ret;
}

matrix3f matrix3f_sub_mat(const matrix3f *left, const matrix3f *right)
{	
	matrix3f ret = *left;
	ret.cols[0] = vector3f_sub_vec(&ret.cols[0], &right->cols[0]);
	ret.cols[1] = vector3f_sub_vec(&ret.cols[1], &right->cols[1]);
	ret.cols[2] = vector3f_sub_vec(&ret.cols[2], &right->cols[2]);
	return ret;
}

matrix3f matrix3f_mult_mat(const matrix3f *left, const matrix3f *right)
{
	matrix3f ret;
	matrix3f leftT = matrix3f_transpose(left);
	for (int i = 0; i < 9; i++) {
		int col = i / 3;
		int row = i % 3;
		ret.elements[col][row] = vector3f_dot(&leftT.cols[row], &right->cols[col]);
	}
	return ret;
}

matrix3f matrix3f_transpose(const matrix3f* mat)
{
	matrix3f ret;
	for (int row = 0; row < 3; row++) {
		for (int col = 0; col < 3; col++) {
			ret.elements[row][col] = mat->elements[col][row];
		}
	}
	return ret;
}

float matrix3f_determinant(const matrix3f* mat)
{
	float a = mat->elements[0][0];
	float b = mat->elements[0][1];
	float c = mat->elements[0][2];
	float d = mat->elements[1][0];
	float e = mat->elements[1][1];
	float f = mat->elements[1][2];
	float g = mat->elements[2][0];
	float h = mat->elements[2][1];
	float i = mat->elements[2][2];

	return a * (e * i - f * h)
		- b * (d * i - f * g)
		+ c * (d * h - e * g);
}

bool matrix3f_invert(const matrix3f* mat, matrix3f* result)
{
	matrix3f ret;
	float det = matrix3f_determinant(mat);
	if (det == 0.0f)
		return false;

	float a = mat->elements[0][0];
	float b = mat->elements[0][1];
	float c = mat->elements[0][2];
	float d = mat->elements[1][0];
	float e = mat->elements[1][1];
	float f = mat->elements[1][2];
	float g = mat->elements[2][0];
	float h = mat->elements[2][1];
	float i = mat->elements[2][2];

	ret.elements[0][0] = e * i - f * h;
	ret.elements[0][1] = c * h - b * i;
	ret.elements[0][2] = b * f - c * e;
	ret.elements[1][0] = f * g - d * i;
	ret.elements[1][1] = a * i - c * g;
	ret.elements[1][2] = c * d - a * f;
	ret.elements[2][0] = d * h - e * g;
	ret.elements[2][1] = g * b - a * h;
	ret.elements[2][2] = a * e - b * d;

	*result = matrix3f_div_scalar(&ret, det);
	return true;
}

bool matrix3f_is_equal(const matrix3f* mat, const matrix3f* other)
{
	bool r0 = vector3f_is_equal(&mat->cols[0], &other->cols[0]);
	bool r1 = vector3f_is_equal(&mat->cols[1], &other->cols[1]);
	bool r2 = vector3f_is_equal(&mat->cols[2], &other->cols[2]);
	return r0 && r1 && r2;
}