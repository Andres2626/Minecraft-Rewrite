#pragma once

#include "Model/IModel.h"

#include <unordered_map>
#include <vector>

#include <lib/gmath/gmath.h>

using namespace MC;

struct StaticBlockInstance
{
	ivec3 pos;
	float brightness;
};

class StaticModelRenderer
{
private:
	std::unordered_map<ModelType, std::vector<StaticBlockInstance>> m_Instances;
public:
	StaticModelRenderer();
	~StaticModelRenderer();
public:
	void Begin();
	void Sumbit(ModelType type, std::vector<StaticBlockInstance> &instances);
	void Sumbit(ModelType type, StaticBlockInstance &instance);
	void End();
};