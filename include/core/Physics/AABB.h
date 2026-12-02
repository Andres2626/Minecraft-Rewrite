#pragma once
#include "common.h"

#include <lib/gmath/gmath.h>

/* stoled from rubydung/phys/AABB.java */

namespace MC 
{
	namespace Physics 
	{

		class MC_API AABB {
		public:
			vec3 p0;
			vec3 p1;
			float epsilon;
		public:
			AABB() = default;
			AABB(const vec3 &p0, const vec3 &p1);
			~AABB();
		public:
			AABB Expand(const vec3 &pos);
			AABB Grow(const vec3 &pos);
		public:
			float ClipXCollide(const AABB &other, float x);
			float ClipYCollide(const AABB &other, float y);
			float ClipZCollide(const AABB &other, float z);
			bool Intersects(const AABB &other);
			void Move(const vec3 &pos);
		};

	}
}
