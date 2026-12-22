#include "Block/Block.h"

#include "Entity/EntityManager.h"

Block::Block(const BlockType& id, u32t texid)
	: m_ID(id), m_TexID(texid)
{
	m_Flags = { 0 };
}

Block::~Block()
{

}

void Block::Update(Level *lev, const ivec3 &pos, Random &random)
{

}

void Block::OnDestroy(Level *lev, const ivec3 &pos, EntityManager &entities)
{
	/* discard if block is air */
	if (m_ID == BlockType::AIR)
		return;

	int spread = 4;
	for (int offsetX = 0; offsetX < spread; offsetX++) {
		for (int offsetY = 0; offsetY < spread; offsetY++) {
			for (int offsetZ = 0; offsetZ < spread; offsetZ++) {
                vec3 o = vector3f_component((float)offsetX, (float)offsetY, (float)offsetZ);
                o = vector3f_add_scalar(&o, 0.5f);
                
                vec3 p = vector3f_component((float)pos.x, (float)pos.y, (float)pos.z);
                vec3 t = vector3f_add_vec(&t, &o);
                t = vector3f_div_scalar(&t, spread);
                
                vec3 m = vector3f_sub_vec(&t, &p);
                m = vector3f_sub_scalar(&m, 0.5f);
                
				auto pl = std::make_unique<Particle>(*lev, t, m, (u32t)m_TexID);
				entities.Register<Particle>(std::move(pl));
			}
		}
	}
}

AABB Block::GetAABB(const ivec3 &pos)
{
	vec3 p0 = vector3f_component((float)pos.x, (float)pos.y, (float)pos.z);
	vec3 p1 = vector3f_component(pos.x + 1.0f, pos.y + 1.0f, pos.z + 1.0f);
	return AABB(p0, p1);
}
