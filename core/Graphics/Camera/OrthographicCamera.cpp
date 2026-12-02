#include "mc.h"

#include "Graphics/Camera/OrthographicCamera.h"

namespace MC
{
	namespace Graphics
	{
		OrthographicCamera::OrthographicCamera(float left, float right, float bottom, float top)
			: Camera(), zright(right), zleft(left), zbottom(bottom), ztop(top)
		{

		}

		OrthographicCamera::OrthographicCamera(float left, float right, float bottom, float top, float near, float far)
			: Camera(), zright(right), zleft(left), zbottom(bottom), ztop(top), znear(near), zfar(far)
		{

		}

		OrthographicCamera::~OrthographicCamera()
		{

		}

		void OrthographicCamera::Update()
		{
			vec.front = vector3f_backward;
			vec.right = vector3f_right;
			vec.up = vector3f_up;
		}

		mat4 OrthographicCamera::GetProjection() const
		{
			return matrix4f_ortho(zleft, zright, zbottom, ztop, znear, zfar);
		}
	}
}