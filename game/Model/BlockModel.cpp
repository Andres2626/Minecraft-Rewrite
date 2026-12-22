#include "Model/BlockModel.h"

#include <Utils/Util.h>

#include <array>

static std::array<ivec3, 4> front = {
	vector3i_component(1, 0, 0),
	vector3i_component(0, 0, 0),
	vector3i_component(0, 1, 0),
	vector3i_component(1, 1, 0)
};

static std::array<ivec3, 4> back = {
	vector3i_component(0, 0, 1),
	vector3i_component(1, 0, 1),
	vector3i_component(1, 1, 1),
	vector3i_component(0, 1, 1)
};

static std::array<ivec3, 4> left = {
	vector3i_component(0, 0, 0),
	vector3i_component(0, 0, 1),
	vector3i_component(0, 1, 1),
	vector3i_component(0, 1, 0)
};

static std::array<ivec3, 4> right = {
	vector3i_component(1, 0, 1),
	vector3i_component(1, 0, 0),
	vector3i_component(1, 1, 0),
	vector3i_component(1, 1, 1)
};

static std::array<ivec3, 4> bottom = {
	vector3i_component(0, 0, 0),
	vector3i_component(1, 0, 0),
	vector3i_component(1, 0, 1),
	vector3i_component(0, 0, 1)
};

static std::array<ivec3, 4> top = {
	vector3i_component(0, 1, 0),
	vector3i_component(0, 1, 1),
	vector3i_component(1, 1, 1),
	vector3i_component(1, 1, 0)
};

ivec3 FaceNormals[] = {
	vector3i_backward,
	vector3i_forward,
	vector3i_left,
	vector3i_right,
	vector3i_down,
	vector3i_up,
};

BlockModel::BlockModel()
{

}

BlockModel::~BlockModel()
{

}

void BlockModel::Build()
{
	mc_assert(false, "not implemented function");
}

void BlockModel::Bind() const
{
	mc_assert(false, "not implemented function");
}

void BlockModel::Unbind() const
{
	mc_assert(false, "not implemented function");
}

ivec3 *BlockModel::GetBlockFace(Face f) const
{
	switch (f)
	{
	case Face::FRONT:
		return front.data();
	case Face::BACK:
		return back.data();
	case Face::LEFT:
		return left.data();
	case Face::RIGHT:
		return right.data();
	case Face::BOTTOM:
		return bottom.data();
	case Face::TOP:
		return top.data();
	default:
		mc_assert(false, "invalid block face");
		break;
	}

	return NULL;
}

ivec3 &BlockModel::GetBlockFaceNormals(Face f) const
{
	mc_assert(((int)f >= 0 && (int)f <= 5), "invalid block face");
	int idx = (int)f;
	return FaceNormals[idx];
}
