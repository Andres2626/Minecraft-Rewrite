#include "util.h"

#define _USE_MATH_DEFINES
#include <math.h>

float math_maxf(float a, float b)
{
	return a > b ? a : b;
}

float math_minf(float a, float b)
{
	return a < b ? a : b;
}

int math_maxi(int a, int b)
{
	return a > b ? a : b;
}

int math_mini(int a, int b)
{
	return a < b ? a : b;
}

float math_clampf(float a, float min, float max)
{
	return math_maxf(min, math_minf(a, max));
}

int math_clampi(int a, int min, int max)
{
	return math_maxi(min, math_mini(a, max));
}

float math_lerp(float a, float b, float t)
{
	return a + (b - a) * t;
}

float math_degress(float rad)
{
	return rad * 180.0f / (float)M_PI;
}

float math_rad(float degress)
{
	return degress * (float)M_PI / 180.0f;
}