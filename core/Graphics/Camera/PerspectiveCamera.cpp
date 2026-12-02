#include "mc.h"

#include "Graphics/Camera/PerspectiveCamera.h"

namespace MC
{
	namespace Graphics
	{
		PerspectiveCamera::PerspectiveCamera(vec3 position)
			: Camera(), aspect(0.0f), near(0.0f), far(0.0f), fov(0.0f)
		{
			m_Frustum = std::make_unique<Frustum>();
			vec.position = position;
			vec.right = vector3f_zero();
			vec.up = vector3f_zero();
			vec.rotation = vector3f_zero();
			vec.front = vector3f_zero();
		}

		PerspectiveCamera::~PerspectiveCamera()
		{

		}

		void PerspectiveCamera::Update()
		{
			vec3 f = vector3f_component(cos(math_rad(vec.rotation.y)) * cos(math_rad(vec.rotation.x)),
				                        sin(math_rad(vec.rotation.y)),
				                        cos(math_rad(vec.rotation.y)) * sin(math_rad(vec.rotation.x)));
			vec.front = vector3f_normalize(&f);

			vec3 r = vector3f_cross(&vec.front, &vector3f_up);
			vec.right = vector3f_normalize(&r);

			vec3 u = vector3f_cross(&vec.right, &vec.front);
			vec.up = vector3f_normalize(&u);

			m_Frustum->Calculate(GetProjection(), GetView());
		}

		mat4 PerspectiveCamera::GetProjection() const
		{
			return matrix4f_perspective(fov, aspect, near, far);
		}
	}
}