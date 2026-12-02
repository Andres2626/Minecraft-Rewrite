#include "matrix2.h"

matrix2f matrix2f_zero()
{
	return matrix2f_scalar(0.0f);
}

matrix2f matrix2f_identity()
{
	return matrix2f_scalar(1.0f);
}

matrix2f matrix2f_scalar(float scalar)
{
	vector2f r0 = vector2f_component(scalar, 0.0f);
	vector2f r1 = vector2f_component(0.0f, scalar);
	return matrix2f_vec2_component(&r0, &r1);
}

matrix2f matrix2f_vec2_component(const vector2f *c0, const vector2f *c1)
{
	matrix2f ret;
	ret.cols[0] = *c0;
	ret.cols[1] = *c1;
	return ret;
}

matrix2f matrix2f_add_scalar(const matrix2f *left, const float right)
{
	matrix2f ret = *left;
	ret.cols[0] = vector2f_add_scalar(&ret.cols[0], right);
	ret.cols[1] = vector2f_add_scalar(&ret.cols[1], right);
	return ret;
}

matrix2f matrix2f_sub_scalar(const matrix2f *left, const float right)
{
	return matrix2f_add_scalar(left, -right);
}

matrix2f matrix2f_mult_scalar(const matrix2f *left, const float right)
{
	matrix2f ret = *left;
	ret.cols[0] = vector2f_mult_scalar(&ret.cols[0], right);
	ret.cols[1] = vector2f_mult_scalar(&ret.cols[1], right);
	return ret;
}

matrix2f matrix2f_div_scalar(const matrix2f *left, const float right)
{
	return matrix2f_mult_scalar(left, 1.0f / right);
}

matrix2f matrix2f_add_mat(const matrix2f *left, const matrix2f *right)
{
	matrix2f ret = *left;
	ret.cols[0] = vector2f_add_vec(&ret.cols[0], &right->cols[0]);
	ret.cols[1] = vector2f_add_vec(&ret.cols[1], &right->cols[1]);
	return ret;
}

matrix2f matrix2f_sub_mat(const matrix2f *left, const matrix2f *right)
{
	matrix2f ret = *left;
	ret.cols[0] = vector2f_sub_vec(&ret.cols[0], &right->cols[0]);
	ret.cols[1] = vector2f_sub_vec(&ret.cols[1], &right->cols[1]);
	return ret;
}

matrix2f matrix2f_mult_mat(const matrix2f *left, const matrix2f *right)
{
	matrix2f ret;
	matrix2f leftT = matrix2f_transpose(left);
	for (int i = 0; i < 4; i++) {
		int col = i / 2;
		int row = i % 2;
		ret.elements[col][row] = vector2f_dot(&leftT.cols[row], &right->cols[col]);
	}
	return ret;
}

matrix2f matrix2f_transpose(const matrix2f *mat)
{
	matrix2f ret;
	for (int row = 0; row < 2; row++) {
		for (int col = 0; col < 2; col++) {
			ret.elements[row][col] = mat->elements[col][row];
		}
	}
	return ret;
}

float matrix2f_determinant(const matrix2f *mat)
{
	return mat->elements[0][0] * mat->elements[1][1] - mat->elements[0][1] * mat->elements[1][0];
}

bool matrix2f_invert(const matrix2f *mat, matrix2f *result)
{
	matrix2f ret;
	float det = matrix2f_determinant(mat);
	if (det == 0.0f)
		return false;

	float e0 = mat->elements[1][1];
	float e1 = -mat->elements[0][1];
	float e2 = -mat->elements[1][0];
	float e3 = mat->elements[0][0];
	ret.elements[0][0] = e0;
	ret.elements[0][1] = e1;
	ret.elements[1][0] = e2;
	ret.elements[1][1] = e3;

	*result = matrix2f_div_scalar(&ret, det);
	return true;
}

bool matrix2f_is_equal(const matrix2f *mat, const matrix2f *other)
{
	bool r0 = vector2f_is_equal(&mat->cols[0], &other->cols[0]);
	bool r1 = vector2f_is_equal(&mat->cols[1], &other->cols[1]);
	return r0 && r1;
}