#include "mc.h"

#include "Graphics/Texture.h"

#include "Graphics/GL/GL.h"

#define MC_FMT "texture"
#include <lib/logger/log.h>

#include <stb_image.h>

namespace MC 
{
	namespace Graphics 
	{
		Texture::Texture()
			: m_ID(0)
		{

		}

		Texture::~Texture()
		{
			if (m_ID != 0)
				glDeleteTextures(1, &m_ID);
		}

		bool Texture::LoadFromFile(const char *virtpath, u32t mode) 
		{
			const char *errmsg = {};
			if (!Image::LoadFromFile(virtpath, &errmsg)) {
				mc_error("error loading image. error {}", errmsg);
				return false;
			}
				
			u32t format = 0;
			switch (nr_channels)
			{
			case 1: 
				format = GL_RED;  
				break;
			case 3: 
				format = GL_RGB;  
				break;
			case 4: 
				format = GL_RGBA; 
				break;
			default:
				mc_error("unsupported image channel format: %i", nr_channels);
				return false;
			}

			if (m_ID == 0)
				glGenTextures(1, &m_ID);

			glBindTexture(GL_TEXTURE_2D, m_ID);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mode);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mode);

			glTexImage2D(GL_TEXTURE_2D, 0, format, x, y, 0, format, GL_UNSIGNED_BYTE, pixels);
			glGenerateMipmap(GL_TEXTURE_2D);

			mc_info("path=%s x=%i y=%i mode=%x format=%x", path, x, y, static_cast<unsigned>(mode), static_cast<unsigned>(format));

			return true;
		}

		void Texture::Bind(u32t id) 
		{
			glActiveTexture(GL_TEXTURE0 + id);
			glBindTexture(GL_TEXTURE_2D, m_ID);
		}

		void Texture::Unbind() 
		{
			glBindTexture(GL_TEXTURE_2D, 0);
		}

	}
}