#pragma once
#include "common.h"
#include "Physics/AABB.h"

#include <lib/gmath/gmath.h>

namespace MC 
{
	namespace Graphics 
    {
		class MC_API Frustum 
        {
		protected:
			/* the frustum array */
			float ft[6][4];
		public:
			Frustum() = default;
			~Frustum() = default;
		public:
			void Calculate(const mat4 &proj, const mat4 &view);
		public:
			bool PointInside(vec3 pos);
			bool CubeInside(Physics::AABB &aabb);
			bool CubeFullyInside(Physics::AABB &aabb);
			bool SphereInside(vec3 pos, float r);
		};

	}
}
