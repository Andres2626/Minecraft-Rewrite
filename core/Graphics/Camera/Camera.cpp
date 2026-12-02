#include "mc.h"

#include "Graphics/Camera/Camera.h"

namespace MC 
{
	namespace Graphics 
	{

		Camera::Camera()
		{

		}

		mat4 Camera::GetView() const
		{
			vec3 p0 = vec.position;
			vec3 front = vector3f_add_vec(&p0, &vec.front);
			return matrix4f_lookAt(&p0, &front, &vec.up);
		}

		bool Camera::InFrustum(Physics::AABB& box)
		{
			return m_Frustum->CubeInside(box);
		}

	}
}