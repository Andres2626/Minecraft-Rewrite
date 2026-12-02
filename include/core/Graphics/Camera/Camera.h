#pragma once
#include "common.h"
#include "Frustum.h"
#include "Physics/AABB.h"

#include <lib/gmath/gmath.h>

namespace MC 
{
	namespace Graphics 
	{
		struct CameraVectors
		{
			vec3 position;
			vec3 rotation;
			vec3 front;
			vec3 up;
			vec3 right;
		};

		class MC_API Camera
		{
		protected:
			std::unique_ptr<Frustum> m_Frustum;
		public:
			CameraVectors vec;
		public:
			Camera();
			~Camera() = default;
		public:
			mat4 GetView() const;
			bool InFrustum(Physics::AABB &box);
		};
	}
}