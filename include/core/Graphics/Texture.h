#pragma once
#include "common.h"

#include "Image.h"

#include "Utils/Error.h"
#include "Utils/NonCopyable.h"

#include <lib/gmath/gmath.h>

namespace MC 
{
	namespace Graphics 
	{

		class MC_API Texture : public Image, public NonCopyable
		{
		public:		
			u32t m_ID;
		public:
			Texture();
			~Texture();
		public:
			bool LoadFromFile(const char *virtpath, u32t mode);
			void Bind(u32t id);
			void Unbind();
		};

	}
}