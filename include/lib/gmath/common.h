#ifndef MC_MATH_COMMON
#define MC_MATH_COMMON

#define MC_MATH_VERSION_MAJOR     1
#define MC_MATH_VERSION_MINOR     0
#define MC_MATH_VERSION_PATCH     0
#define MC_MATH_VERSION    ((MC_MATH_VERSION_MAJOR * 10000) + (MC_MATH_VERSION_MINOR * 100) + MC_MATH_VERSION_PATCH)
#define MC_MATH_VERSION_STRING    "v1.0.0"

#ifdef _MSC_VER
#define MC_MATH_API __cdecl
#else
#define MC_MATH_API
#endif

#endif /* !MC_MATH_COMMON */
