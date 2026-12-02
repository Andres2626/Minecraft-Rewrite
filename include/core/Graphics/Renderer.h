#pragma once
#include "common.h"

#include "BlendValue.h"
#include "DepthValue.h"

#include <lib/gmath/gmath.h>

namespace MC 
{
	namespace Graphics 
	{

		struct RendererCapabilities
		{
			const char *version;
			const char *vendor;
			const char *renderer;
			const char *shaderVer;

			bool supportVFShader;
			bool supportVBO;
			bool supportVAO;
			bool supportInstancedDraw;
			bool supportInstancedAttribs;
		};

		class MC_API Renderer 
		{
        public:
            static void Init();
		public:
			static void Enable(u32t func);
			static void Disable(u32t func);
		public:
			static void ClearColor(const vec3 &color);
			static void Viewport(const ivec2 &pos, const ivec2 &size);
		public:
			static void DepthFunc(const DepthValue &val);
			static void BlendFunc(const BlendValue &sfactor, const BlendValue &dfactor);
		public:
			static void CullFace(u32t mode);
			static void FrontFace(u32t mode);
		public:
			static void DrawArrays(u32t mode, size_t size);
			static void DrawElements(u32t mode, size_t size);
			static void DrawElements(u32t mode, size_t size, const void* indices);
			static void DrawElementsInstanced(u32t mode, size_t count, const void *indices, size_t icount);
		public:
			static void Clear(u32t mode);
		public:
			static RendererCapabilities &GetCapabilities();
		};

	}
}