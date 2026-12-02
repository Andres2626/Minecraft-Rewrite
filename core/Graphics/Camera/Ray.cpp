#include "mc.h"

#include "Graphics/Camera/Ray.h"

namespace MC 
{
	namespace Graphics 
	{

		vec3 Ray::GetRay(float step, vec3 pos, vec3 dir) 
		{
			/* calculate parametric equation of the camera */
			vec3 d = vector3f_mult_scalar(&dir, step);
			return vector3f_add_vec(&pos, &d);
		}
	}
}