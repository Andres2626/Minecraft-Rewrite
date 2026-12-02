#pragma once

#include <lib/gmath/gmath.h>

struct FogProperties 
{
	vec4 color;
	float density;
};

struct GameProperties {
	ivec3 LevelSize;
	vec3 SkyColor;

	FogProperties fg0;
	FogProperties fg1;
	bool fullscreen;

	GameProperties()
	{
		LevelSize = vector3i_component(256, 64, 256);
		SkyColor = vector3f_component(0.5f, 0.8f, 1.0f);
		fg0.color = vector4f_component(14.0f, 11.0f, 10.0f, 1.0f);
		fg1.color = vector4f_component(254.0, 251.0f, 250.0f, 1.0f);
		fg0.density = 0.001f;
		fg1.density = 0.06f;
		fullscreen = false;
		fg0.color = vector4f_div_scalar(&fg0.color, 255.0f);
		fg1.color = vector4f_div_scalar(&fg1.color, 255.0f);
	}
};

extern GameProperties GlobalGP;