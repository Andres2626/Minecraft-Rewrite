#include "Chunk/Chunk.h"

#include "Level/Level.h"
#include "Model/ModelManager.h"
#include "Model/BlockModel.h"

#include <Graphics/Shader/Shaderflags.h>
#include <Graphics/Renderer.h>
#include <Utils/Profiler.h>
#include <Utils/Util.h>

Chunk::Chunk(Level *level, const ivec3 &pos)
   : m_Pos(pos)
{
	m_Level = level;
	m_Dirty = true;
	m_Queued = false;

	/* build chunk box */
	ivec3 p0 = vector3i_mult_scalar(&pos, CHUNK_XYZ);
	ivec3 p1 = vector3i_add_scalar(&p0, CHUNK_XYZ);
	m_Box = AABB(vector3f_vector3i(&p0), vector3f_vector3i(&p1));

	Build();
}

Chunk::~Chunk() 
{

}

void Chunk::Build() 
{
	/* if the chunk is marked as 'dirty', rebuild the vertices and indices */
	if (!m_Dirty)
		return; /* advoid chunk rebuilding */

	m_ChunkMesh.Build(m_Level, vector3f_vector3i(&m_Pos));

	m_Dirty = false;
}

void Chunk::Render() const
{
	PROFILE_FUNCTION();
	m_ChunkMesh.Render();
}