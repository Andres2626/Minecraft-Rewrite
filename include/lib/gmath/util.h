#ifndef MC_MATH_UTIL
#define MC_MATH_UTIL

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

float MC_MATH_API math_maxf(float a, float b);
float MC_MATH_API math_minf(float a, float b);
int MC_MATH_API math_maxi(int a, int b);
int MC_MATH_API math_mini(int a, int b);
float MC_MATH_API math_clampf(float a, float min, float max);
int MC_MATH_API math_clampi(int a, int min, int max);
float MC_MATH_API math_lerp(float a, float b, float t);
float MC_MATH_API math_degress(float rad);
float MC_MATH_API math_rad(float degress);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !MC_MATH_UTIL */
