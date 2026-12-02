#include "matrix4.h"

#include "matrix3.h"

matrix4f matrix4f_zero()
{
	return matrix4f_scalar(0.0f);
}

matrix4f matrix4f_identity()
{
	return matrix4f_scalar(1.0f);
}

matrix4f matrix4f_scalar(float scalar)
{
	vector4f r0 = vector4f_component(scalar, 0.0f, 0.0f, 0.0f);
	vector4f r1 = vector4f_component(0.0f, scalar, 0.0f, 0.0f);
	vector4f r2 = vector4f_component(0.0f, 0.0f, scalar, 0.0f);
	vector4f r3 = vector4f_component(0.0f, 0.0f, 0.0f, scalar);
	return matrix4f_vec4_component(&r0, &r1, &r2, &r3);
}

matrix4f matrix4f_vec4_component(const vector4f *c0, const vector4f *c1, const vector4f *c2, const vector4f *c3)
{
	matrix4f ret;
	ret.cols[0] = *c0;
	ret.cols[1] = *c1;
	ret.cols[2] = *c2;
	ret.cols[3] = *c3;
	return ret;
}

matrix4f matrix4f_add_scalar(const matrix4f *left, const float right)
{
	matrix4f ret = *left;
	ret.cols[0] = vector4f_add_scalar(&ret.cols[0], right);
	ret.cols[1] = vector4f_add_scalar(&ret.cols[1], right);
	ret.cols[2] = vector4f_add_scalar(&ret.cols[2], right);
	ret.cols[3] = vector4f_add_scalar(&ret.cols[3], right);
	return ret;
}

matrix4f matrix4f_sub_scalar(const matrix4f *left, const float right)
{
	return matrix4f_add_scalar(left, -right);
}

matrix4f matrix4f_mult_scalar(const matrix4f *left, const float right)
{
	matrix4f ret = *left;
	ret.cols[0] = vector4f_mult_scalar(&ret.cols[0], right);
	ret.cols[1] = vector4f_mult_scalar(&ret.cols[1], right);
	ret.cols[2] = vector4f_mult_scalar(&ret.cols[2], right);
	ret.cols[3] = vector4f_mult_scalar(&ret.cols[3], right);
	return ret;
}

matrix4f matrix4f_div_scalar(const matrix4f *left, const float right)
{
	return matrix4f_mult_scalar(left, 1.0f / right);
}

matrix4f matrix4f_add_mat(const matrix4f *left, const matrix4f *right)
{
	matrix4f ret = *left;
	ret.cols[0] = vector4f_add_vec(&ret.cols[0], &right->cols[0]);
	ret.cols[1] = vector4f_add_vec(&ret.cols[1], &right->cols[1]);
	ret.cols[2] = vector4f_add_vec(&ret.cols[2], &right->cols[2]);
	ret.cols[3] = vector4f_add_vec(&ret.cols[3], &right->cols[3]);
	return ret;
}

matrix4f matrix4f_sub_mat(const matrix4f *left, const matrix4f *right)
{
	matrix4f ret = *left;
	ret.cols[0] = vector4f_sub_vec(&ret.cols[0], &right->cols[0]);
	ret.cols[1] = vector4f_sub_vec(&ret.cols[1], &right->cols[1]);
	ret.cols[2] = vector4f_sub_vec(&ret.cols[2], &right->cols[2]);
	ret.cols[3] = vector4f_sub_vec(&ret.cols[3], &right->cols[3]);
	return ret;
}

matrix4f matrix4f_mult_mat(const matrix4f *left, const matrix4f *right)
{
	matrix4f ret;
	matrix4f leftT = matrix4f_transpose(left);
	for (int i = 0; i < 16; i++) {
		int col = i / 4;
		int row = i % 4;
		ret.elements[col][row] = vector4f_dot(&leftT.cols[row], &right->cols[col]);
	}
	return ret;
}

matrix4f matrix4f_transpose(const matrix4f *mat)
{
	matrix4f ret;
	for (int row = 0; row < 4; row++) {
		for (int col = 0; col < 4; col++) {
			ret.elements[row][col] = mat->elements[col][row];
		}
	}
	return ret;
}

float matrix4f_determinant(const matrix4f *mat)
{
	float a = mat->elements[0][0];
	float b = mat->elements[0][1];
	float c = mat->elements[0][2];
	float d = mat->elements[0][3];
	float e = mat->elements[1][0];
	float f = mat->elements[1][1];
	float g = mat->elements[1][2];
	float h = mat->elements[1][3];
	float i = mat->elements[2][0];
	float j = mat->elements[2][1];
	float k = mat->elements[2][2];
	float l = mat->elements[2][3];
	float m = mat->elements[3][0];
	float n = mat->elements[3][1];
	float o = mat->elements[3][2];
	float p = mat->elements[3][3];

	matrix3f c1;
	c1.cols[0] = vector3f_component(f, g, h);
	c1.cols[1] = vector3f_component(j, k, l);
	c1.cols[2] = vector3f_component(n, o, p);
	float d1 = matrix3f_determinant(&c1);


	c1.cols[0] = vector3f_component(e, g, h);
	c1.cols[1] = vector3f_component(i, k, l);
	c1.cols[2] = vector3f_component(m, o, p);
	float d2 = matrix3f_determinant(&c1);

	c1.cols[0] = vector3f_component(e, f, h);
	c1.cols[1] = vector3f_component(i, j, l);
	c1.cols[2] = vector3f_component(m, n, p);
	float d3 = matrix3f_determinant(&c1);

	c1.cols[0] = vector3f_component(e, f, g);
	c1.cols[1] = vector3f_component(i, j, k);
	c1.cols[2] = vector3f_component(m, n, o);
	float d4 = matrix3f_determinant(&c1);
	return (a * d1) - (b * d2) + (c * d3) - (d * d4);
}

bool matrix4f_invert(const matrix4f *mat, matrix4f *result)
{
	float a = mat->elements[0][0];
	float b = mat->elements[0][1];
	float c = mat->elements[0][2];
	float d = mat->elements[0][3];
	float e = mat->elements[1][0];
	float f = mat->elements[1][1];
	float g = mat->elements[1][2];
	float h = mat->elements[1][3];
	float i = mat->elements[2][0];
	float j = mat->elements[2][1];
	float k = mat->elements[2][2];
	float l = mat->elements[2][3];
	float m = mat->elements[3][0];
	float n = mat->elements[3][1];
	float o = mat->elements[3][2];
	float p = mat->elements[3][3];

	float det = matrix4f_determinant(mat);
	if (det == 0.0f)
		return false;

	matrix3f cf;
	matrix4f ret;

	cf.cols[0] = vector3f_component(f, g, h);
	cf.cols[1] = vector3f_component(j, k, l);
	cf.cols[2] = vector3f_component(n, o, p);
	ret.elements[0][0] = matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(e, g, h);
	cf.cols[1] = vector3f_component(i, k, l);
	cf.cols[2] = vector3f_component(m, o, p);
	ret.elements[1][0] = -matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(e, f, h);
	cf.cols[1] = vector3f_component(i, j, l);
	cf.cols[2] = vector3f_component(m, n, p);
	ret.elements[2][0] = matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(e, f, g);
	cf.cols[1] = vector3f_component(i, j, k);
	cf.cols[2] = vector3f_component(m, n, o);
	ret.elements[3][0] = -matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(b, c, d);
	cf.cols[1] = vector3f_component(j, k, l);
	cf.cols[2] = vector3f_component(n, o, p);
	ret.elements[0][1] = -matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, c, d);
	cf.cols[1] = vector3f_component(i, k, l);
	cf.cols[2] = vector3f_component(m, o, p);
	ret.elements[1][1] = matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, b, d);
	cf.cols[1] = vector3f_component(i, j, l);
	cf.cols[2] = vector3f_component(m, n, p);
	ret.elements[2][1] = -matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, b, c);
	cf.cols[1] = vector3f_component(i, j, k);
	cf.cols[2] = vector3f_component(m, n, o);
	ret.elements[3][1] = matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(b, c, d);
	cf.cols[1] = vector3f_component(f, g, h);
	cf.cols[2] = vector3f_component(n, o, p);
	ret.elements[0][2] = matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, c, d);
	cf.cols[1] = vector3f_component(e, g, h);
	cf.cols[2] = vector3f_component(m, o, p);
	ret.elements[1][2] = -matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, b, d);
	cf.cols[1] = vector3f_component(e, f, h);
	cf.cols[2] = vector3f_component(m, n, p);
	ret.elements[2][2] = matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, b, c);
	cf.cols[1] = vector3f_component(e, f, g);
	cf.cols[2] = vector3f_component(m, n, o);
	ret.elements[3][2] = -matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(b, c, d);
	cf.cols[1] = vector3f_component(f, g, h);
	cf.cols[2] = vector3f_component(j, k, l);
	ret.elements[0][3] = -matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, c, d);
	cf.cols[1] = vector3f_component(e, g, h);
	cf.cols[2] = vector3f_component(i, k, l);
	ret.elements[1][3] = matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, b, d);
	cf.cols[1] = vector3f_component(e, f, h);
	cf.cols[2] = vector3f_component(i, j, l);
	ret.elements[2][3] = -matrix3f_determinant(&cf);

	cf.cols[0] = vector3f_component(a, b, c);
	cf.cols[1] = vector3f_component(e, f, g);
	cf.cols[2] = vector3f_component(i, j, k);
	ret.elements[3][3] = matrix3f_determinant(&cf);

	*result = matrix4f_div_scalar(&ret, det);
	return true;
}

bool matrix4f_is_equal(const matrix4f *mat, const matrix4f *other)
{
	bool c0 = vector4f_is_equal(&mat->cols[0], &other->cols[0]);
	bool c1 = vector4f_is_equal(&mat->cols[1], &other->cols[1]);
	bool c2 = vector4f_is_equal(&mat->cols[2], &other->cols[2]);
	bool c3 = vector4f_is_equal(&mat->cols[3], &other->cols[3]);
	return c0 && c1 && c2 && c3;
}