#pragma once
#include "common.h"

#include "../Texture.h"

#include <gmath/gmath.h>

namespace MC 
{
	namespace Graphics 
	{
		
        struct Glyph
        {
            vec2 uvBegin;
            vec2 uvEnd;
            int advance;
        };

        class IFont
        {
        public:
            virtual ~IFont() = default;
        public:
            virtual Texture &GetTexture() = 0;
            virtual const Glyph &GetGlyph(u8t c) const = 0;
        };
        
	}
}