#include "Level/Level.h"

#include "Chunk/Chunk.h"
#include "Player/Player.h"

#include "GameProperties.h"
#include "Block/BlockManager.h"

#include <Filesystem/VirtualFileSystem.h>
#include <Utils/Util.h>
#include <Utils/gzip.h>

#define MC_FMT "level"
#include <lib/logger/log.h>

#include <string.h>

#define _USE_MATH_DEFINES
#include <math.h>

using namespace File;

Level::Level(const ivec3 &size)
	: m_Size(size), m_LevelFile("/save/level.dat")
{
	m_Volume = (size_t)(size.x * size.z * size.y);
	if (!m_Volume) {
		mc_fatal("invalid size x=%i y=%i z=%i", size.x, size.z, size.y);
		return;
	}

	if (!m_TerrainAtlas.LoadFromFile("/terrain.png", GL_NEAREST)) {
		mc_fatal("failed to open texture file: \"%s\"", m_TerrainAtlas.path);
		return;
	}
	m_TerrainAtlas.Free();

	/* create level array */
	m_Blocks.resize(size.x * size.y * size.z);
	m_HeightMap.resize(size.x * size.z);

	/* check if level file exits */
	if (!Levelcheck()) {
		/* generate height map with noise algorithm */
		if (!BuildMap())
			return;

		/* create level.dat */
		if (!Save())
			return;
	}
	else {
		/* 
		* if the level.dat is found, load direcly instead of build the blocks, 
		* load the file and copy buffer to blocks, as was done in the original 
		* version of Java.
		*/
		if (!Load())
			return;

		for (int x = 0; x < m_Size.x; x++) {
			for (int z = 0; z < m_Size.z; z++) {
				UpdateHeightMap(x, z);
			}
		}
	}

	m_Shader = &ShaderManager::Get("chunk");
	m_ChunkManager = std::make_unique<ChunkManager>(this);
	m_ChunkManager->Create();

	m_Shader->Bind();
	m_Shader->SetUniform("s_t1", 0);
	m_Shader->SetUniform("s_fcolor0", GlobalGP.fg0.color);
	m_Shader->SetUniform("s_fdensity0", GlobalGP.fg0.density);
	m_Shader->SetUniform("s_fcolor1", GlobalGP.fg1.color);
	m_Shader->SetUniform("s_fdensity1", GlobalGP.fg1.density);

	mc_info("save_file=%s x=%i y=%i z=%i size=%i renderer_size=%i", m_LevelFile.c_str(), size.x, 
		    size.z, size.y, m_Volume, m_ChunkManager->GetChunksCount());
}

Level::~Level()
{
	m_Blocks.clear();
	m_HeightMap.clear();
	mc_info("finished");
}

void Level::UpdateHeightMap(int x, int z)
{
	int y = m_Size.y;
	while (y--) {
		if (IsLightBlocker({ x, y, z })) {
			m_HeightMap[x + z * m_Size.x] = y;
			return;
		}
	}

	m_HeightMap[x + z * m_Size.x] = 0;
}

bool Level::IsSolidTile(const ivec3 &pos)
{
	if (IsOutOfBounds(pos))
		return false; 

	Block& blk = BlockManager::GetBlockType(GetBlockType(pos));
	return blk.GetBlockFlags().Collision ? 1 : 0;
}

bool Level::IsLightBlocker(const ivec3 &pos)
{
	return IsSolidTile(pos);
}

float Level::GetBrigthness(const ivec3 &pos)
{
	return IsLit(pos) ? 1.0f : 0.5f;
}

bool Level::IsLit(const ivec3& pos)
{
	/* if the block is out of bounds, mark the block as light */
	if (IsOutOfBounds(pos))
		return true;

	return pos.y >= m_HeightMap[pos.x + pos.z * m_Size.x];
}

bool Level::IsOutOfBounds(const ivec3 &pos)
{
	if (pos.x < 0 || pos.y < 0 || pos.z < 0 ||
		pos.x >= m_Size.x || pos.y >= m_Size.y ||
		pos.z >= m_Size.z) {
		return true;
	}

	return false;
}

bool Level::Levelcheck() 
{
	return VirtualFileSystem::Exists(m_LevelFile.c_str());
}

bool Level::Save() 
{
	mc_info("saving file=%s", m_LevelFile.c_str());

	size_t outSize = 0;

	/* compress level */
	u8t *raw = Utils::compress(m_Blocks.data(), m_Volume, &outSize);
	if (!raw) {
		mc_fatal("error compressing level");
		return false;
	}

	FileHandle fp = VirtualFileSystem::Open(m_LevelFile.c_str(), FileMode::Write);
	if (fp.handle == MC_FILE_INVALID) {
		free(raw);
		mc_fatal("failed to open level file: \"%s\"", m_LevelFile.c_str());
		return false;
	}

	if (!VirtualFileSystem::Write(fp, raw, outSize)) {
		VirtualFileSystem::Close(fp);
		free(raw);
		mc_fatal("failed to write level file: \"%s\"", m_LevelFile.c_str());
		return false;
	}

	VirtualFileSystem::Close(fp);
	free(raw);
	return true;
}

bool Level::Load() 
{
	mc_info("loading level file=./%s", m_LevelFile.c_str());

	size_t outSize = 0, inSize = 0;

	FileHandle fp = VirtualFileSystem::Open(m_LevelFile.c_str(), FileMode::ReadWrite);
	if (fp.handle == MC_FILE_INVALID) {
		mc_fatal("failed to open level file: \"%s\"", m_LevelFile.c_str());
		return false;
	}

	inSize = VirtualFileSystem::Size(fp);
	if (inSize == 0) {
		VirtualFileSystem::Close(fp);
		mc_fatal("invalid level size");
		return false;
	}

	char *filbuff = (char*)malloc(inSize);
	if (!filbuff) {
		VirtualFileSystem::Close(fp);
		mc_fatal("error allocating level file buffer");
		return false;
	}

	if (VirtualFileSystem::Read(fp, filbuff, inSize) == 0) {
		VirtualFileSystem::Close(fp);
		free(filbuff);
		mc_fatal("failed to read level file: \"%s\"", m_LevelFile.c_str());
		return false;
	}
	
	/* decompress data */
	unsigned char* raw = Utils::decompress(filbuff, inSize, &outSize);
	free(filbuff);
	if (!raw) {
		VirtualFileSystem::Close(fp);
		mc_fatal("error decompressing level");
		return false;
	}

	if (outSize != m_Volume) {
		VirtualFileSystem::Close(fp);
		free(raw);
		mc_fatal("invalid decompressed file size");
		return false;
	}

	VirtualFileSystem::Close(fp);
	memcpy(m_Blocks.data(), raw, outSize);
	free(raw);
	return true;
}

bool Level::BuildMap()
{
	bool ret = true;
	int count = m_Size.x * m_Size.y * m_Size.z / (256 * 64);

	/*
	 * maps[0] = first map;
	 * maps[1] = second map;
	 * maps[2] = cliffs
	 * maps[3] = rock
	 */
	int *maps[4];
	for (int i = 0; i < 4; i++) {
		maps[i] = (int*)malloc(m_Size.x * m_Size.z * sizeof(int));
		if (!maps[i]) {
			mc_fatal("error generating noise map");
			ret = false;
			goto out_noise_err;
		}

		/* 0 for first and second map and 1 for cliffs and rocks */
		int octave = (i >= 2) ? 1 : 0;
		PerlinNoiseFilter noise(octave);

		if (!noise.read(m_Size.x, m_Size.z, maps[i])) {
			mc_fatal("error reading noise");
			ret = false;
			goto out_noise_err;
		}
	}

	for (int x = 0; x < m_Size.x; x++) {
		for (int y = 0; y < m_Size.y; y++) {
			for (int z = 0; z < m_Size.z; z++) {
				int idx = x + z * m_Size.x;
				int fHv = maps[0][idx];
				int sHv = maps[1][idx];

				if (maps[2][idx] < 128)
					sHv = fHv;

				int maxHeight = math_maxi(sHv, fHv) / 8 + m_Size.y / 3;
				int maxRockHeight = maps[3][idx] / 8 + m_Size.y / 3;

				m_HeightMap[x + z * m_Size.x] = maxHeight;

				if (maxRockHeight > maxHeight - 2)
					maxRockHeight = maxHeight - 2;

				int index = GetBlockIndex({x, y, z});
				int id = 0;

				if (y == maxHeight)
					id = (int)BlockType::GRASS;

				if (y < maxHeight)
					id = (int)BlockType::DIRT;

				if (y <= maxRockHeight)
					id = (int)BlockType::ROCK;

				m_Blocks[index] = (u8t)id;
			}
		}
	}

    /* cave generation based on version c0.0.11a */
	for (int i = 0; i < count; i++) {
		vector3f u = vector3f_component(m_Random.NextFloat() * m_Size.x, m_Random.NextFloat() * m_Size.y, m_Random.NextFloat() * m_Size.z);
		int len = (int)(m_Random.NextFloat() + m_Random.NextFloat() * 150.0f);
		float dir1 = m_Random.NextFloat() * M_PI * 2.0f;
		float dira1 = 0.0f;
		float dir2 = m_Random.NextFloat() * M_PI * 2.0f;
		float dira2 = 0.0f;

		for (int l = 0; l < len; l++) {
			u.x = u.x + sinf(dir1) * cosf(dir2);
			u.y = u.y + cosf(dir1) * cosf(dir2);
			u.z = u.z + sinf(dir2);
			dir1 += dira1 * 0.2f;
			dira1 *= 0.9f;
			dira1 += m_Random.NextFloat() - m_Random.NextFloat();
			dir2 *= 0.5f;
			dira2 *= 0.9f;
			dira2 += m_Random.NextFloat() - m_Random.NextFloat();
			float size = sinf((float)l * M_PI / (float)len) * 2.5f + 1.0f;

			for (int xx = (int)(u.x - size); xx <= (int)(u.x + size); xx++) {
				for (int yy = (int)(u.y - size); yy <= (int)(u.y + size); yy++) {
					for (int zz = (int)(u.z - size); zz <= (int)(u.z + size); zz++) {
						float xd = (float)xx - u.x;
						float yd = (float)yy - u.y;
						float zd = (float)zz - u.z;
						float d = xd * xd + yd * yd * 2.0f + zd * zd;

						if (d < size * size && xx >= 1 && yy >= 1 && zz >= 1 && xx < m_Size.x - 1 && yy < m_Size.y - 1 && zz < m_Size.z - 1) {
							int idx = GetBlockIndex({ xx, yy, zz });
							if (m_Blocks[idx] == (int)BlockType::ROCK) {
								m_Blocks[idx] = (int)BlockType::AIR;
							}
						}

					}
				}
			}
		}
	}

out_noise_err:
	for (int i = 0; i < 4; i++)
		free(maps[i]);
	return ret;
}

void Level::Render(Player *player) 
{
	PROFILE_FUNCTION();
	/*
	 * Actually, this shouldn't go here.
	 * TODO: Create the Render3D, Scene3D and RenderCommand classes.
	 */
	m_Shader->Bind();
	m_Shader->SetUniform("s_VP", player->GetVP());
	m_Shader->SetUniform("s_cpos", player->Cam.vec.position);

	m_TerrainAtlas.Bind(0);

	/* render all chunk model instances */
	m_Shader->SetUniform("s_RenderBush", true);
	m_ChunkManager->Render(1, player);

	m_Shader->SetUniform("s_RenderBush", false);
	m_ChunkManager->Render(0, player);
}

void Level::Update()
{
	PROFILE_FUNCTION();
	int totalTiles = (int)m_Volume;
	int ticks = totalTiles / 400;

	for (int i = 0; i < ticks; ++i) {
		ivec3 pos = { m_Random.NextInt(m_Size.x), m_Random.NextInt(m_Size.y) , m_Random.NextInt(m_Size.z) };
		Block& blk = BlockManager::GetBlockType(GetBlockType(pos));
		if (!blk.GetBlockFlags().Update)
			continue; /* avoid call update() many times */

		if (blk.GetID() != (BlockType)0)
			blk.Update(this, pos, m_Random);
	}

	m_ChunkManager->Update();
}

void Level::Tick()
{
	m_ChunkManager->Tick();
}

void Level::SetTile(const ivec3& blockpos, BlockType type) 
{
	if (IsOutOfBounds(blockpos))
		return;

	/* set block type in the array */
	int index = GetBlockIndex(blockpos);
	if (m_Blocks[index] == (u8t)type)
		return;

	m_Blocks[index] = (int)type;
	
	UpdateHeightMap(blockpos.x, blockpos.z);
	m_ChunkManager->MarkDirty(blockpos);
}

void Level::DestroyBlock(const ivec3& blockpos)
{
	Block &block = BlockManager::GetBlockType(GetBlockType(blockpos));
	block.OnDestroy(this, blockpos, *m_EntityManager);
	SetTile(blockpos, BlockType::AIR);
}

BlockType Level::GetBlockType(const ivec3 &pos)
{
	if (IsOutOfBounds(pos))
		return BlockType::AIR;

	int index = GetBlockIndex(pos);
	return (BlockType)m_Blocks[index];
}

std::vector<AABB> &Level::GetCubes(const AABB &aabb) 
{
	m_cubes.clear();

	ivec3 z = vector3i_zero();
	ivec3 p0 = vector3i_component((int)aabb.p0.x, (int)aabb.p0.y, (int)aabb.p0.z);
	ivec3 p1 = vector3i_component((int)aabb.p1.x, (int)aabb.p1.y, (int)aabb.p1.z);
	p1 = vector3i_add_scalar(&p1, 1);

	p0 = vector3i_max(&p0, &z);
	vector3i_clamp(&p0, &z, &m_Size);

	/* check all player adjacent blocks */
	for (int x3 = (int)p0.x; x3 < p1.x; ++x3) {
		for (int y3 = (int)p0.y; y3 < p1.y; ++y3) {
			for (int z3 = (int)p0.z; z3 < p1.z; ++z3) {
				if (!IsSolidTile({x3, y3, z3}))
					continue;
				Block& blk = BlockManager::GetBlockType(GetBlockType({ x3, y3, z3 }));
				AABB box = blk.GetAABB({x3, y3, z3});
				m_cubes.push_back(box);
			}
		}
	}

	return m_cubes;
}

void Level::SetEntityManager(EntityManager *entities)
{
	m_EntityManager = entities;
}

int Level::GetBlockIndex(const ivec3& block)
{
	return (block.y * m_Size.z + block.z) * m_Size.x + block.x;
}

ChunkManager* Level::GetChunkManager() const
{
	return m_ChunkManager.get();
}
