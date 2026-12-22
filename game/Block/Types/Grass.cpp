#include "Block/Types/Grass.h"

#include "Level/Level.h"

GrassBlock::GrassBlock()
	: Block(BlockType::GRASS, 3)
{
	front = vector2f_component(3 * UV_COORD, 0);
	back = front;
	left = front;
	right = front;
	bottom = vector2f_component(2 * UV_COORD, 0);
	top = vector2f_component(0, 0);

    m_Flags.Update = 1;
    m_Flags.Collision = 1;
    m_ModelType = ModelType::BLOCK;
}

GrassBlock::~GrassBlock()
{
}

void GrassBlock::Update(Level *lev, const ivec3 &pos, Random &random)
{
    ivec3 p0 = pos;
    Block::Update(lev, p0, random);

    if (lev->IsLit(pos)) {
        for (int i = 0; i < 4; ++i) {
            ivec3 tp = vector3i_component(random.NextInt(3) - 1, random.NextInt(5) - 3, random.NextInt(3) - 1);
            tp = vector3i_add_vec(&tp, &p0);

            if (lev->GetBlockType(tp) == BlockType::DIRT && lev->IsLit(tp))
                lev->SetTile(tp, BlockType::GRASS);
        }
    }
    else
        lev->SetTile(pos, BlockType::DIRT);
}
