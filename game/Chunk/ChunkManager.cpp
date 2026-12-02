#include "Chunk/ChunkManager.h"

#include "Level/Level.h"

#include <Utils/Profiler.h>


ChunkManager::ChunkManager(Level *lev)
	: m_Level(lev), m_ChunkUpdates(0), m_DrawCalls(0)
{
	m_Shader = &ShaderManager::Get("chunk");
}

ChunkManager::~ChunkManager()
{
}

void ChunkManager::Create()
{
	/* avoid set model matrix every frame */
	m_Shader->Bind();
	m_Shader->SetUniform("s_M", matrix4f_identity());

	auto ab = m_Level->GetSize();
	for (int cx = 0; cx < ab.x / CHUNK_XYZ; cx++) {
		for (int cy = 0; cy < ab.y / CHUNK_XYZ; cy++) {
			for (int cz = 0; cz < ab.z / CHUNK_XYZ; cz++) {
				int index = GetChunkIndex({ cx, cy, cz });

				/*
				 * for avoid call to destructor when chunk inserting in the
				 * map use this instead of map::emplace(index chunk{...})
				 */
				m_Chunks.emplace(std::piecewise_construct,
					std::forward_as_tuple(index),
					std::forward_as_tuple(m_Level, ivec3{ cx, cy, cz }));
			}
		}
	}
}

void ChunkManager::Render(int layer, Player *player)
{
	PROFILE_FUNCTION();

	if (layer == 1)	
		m_ModelRender.Begin();

	Renderer::Enable(GL_CULL_FACE);

	for (auto& n : m_Chunks) {
		Chunk &chunk = n.second;
		bool isInFrustum = player->Cam.InFrustum(n.second.GetBox());
		if (!isInFrustum)
			continue;

		if (layer == 0) {
			m_DrawCalls++;
			chunk.Render();
		}
		else if (layer == 1)
			m_ModelRender.Sumbit(ModelType::BUSH, chunk.GetBushInstances());
	}

	Renderer::Disable(GL_CULL_FACE);

	if (layer == 1) {
		Renderer::Enable(GL_BLEND);
		m_ModelRender.End();
		Renderer::Disable(GL_BLEND);
	}
}

void ChunkManager::Update()
{
	int builds = 0;
	while (!m_DirtyChunks.empty() && builds < 4)
	{
		int index = m_DirtyChunks.front();
		m_DirtyChunks.pop();

		auto it = m_Chunks.find(index);
		if (it == m_Chunks.end())
			continue;

		it->second.Build();
		it->second.SetDirty(false);

		m_ChunkUpdates++;
		builds++;
	}

	builds = 0;
}

void ChunkManager::Tick()
{
	m_ChunkUpdates = 0;
	m_DrawCalls = 0;
}

void ChunkManager::MarkDirty(const ivec3 &blockpos)
{
	ivec3 chunk = vector3i_div_scalar(&blockpos, CHUNK_XYZ);

	AddDirtyChunk(chunk);

	int lx = blockpos.x % CHUNK_XYZ;
	int ly = blockpos.y % CHUNK_XYZ;
	int lz = blockpos.z % CHUNK_XYZ;

	/* add adjacent chunks if block is a border  */
	if (lx == 0)
		AddDirtyChunk(vector3i_add_vec(&chunk, &vector3i_left));
	if (lx == (CHUNK_XYZ - 1))
		AddDirtyChunk(vector3i_add_vec(&chunk, &vector3i_right));
	if (ly == 0)
		AddDirtyChunk(vector3i_add_vec(&chunk, &vector3i_down));
	if (ly == (CHUNK_XYZ - 1))
		AddDirtyChunk(vector3i_add_vec(&chunk, &vector3i_up));
	if (lz == 0)
		AddDirtyChunk(vector3i_add_vec(&chunk, &vector3i_backward));
	if (lz == (CHUNK_XYZ - 1))
		AddDirtyChunk(vector3i_add_vec(&chunk, &vector3i_forward));
}

void ChunkManager::AddDirtyChunk(const ivec3& chunkpos)
{
	if (chunkpos.x < 0 || chunkpos.y < 0 || chunkpos.z < 0)
		return;

	int index = GetChunkIndex(chunkpos);
	auto it = m_Chunks.find(index);
	if (it == m_Chunks.end())
		return;

	Chunk &chunk = it->second;

	if (!chunk.GetDirty()) {
		chunk.SetDirty(true);
		m_DirtyChunks.push(index);
	}
}

int ChunkManager::GetChunkIndex(const ivec3 &chunk)
{
	return (chunk.y * CHUNK_XYZ + chunk.z) * CHUNK_XYZ + chunk.x;
}
