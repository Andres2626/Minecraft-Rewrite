#include "Entity/Entity.h"

#include "Level/Level.h"

#include <math.h>

Entity::Entity(Level &level)
	: m_Level(level)
{
	attr.isDead = false;
	attr.isGround = false;
	attr.size = vector2f_component(0.3f, 0.9f);
	attr.pos = vector3f_zero();
	attr.motion = vector3f_zero();
	attr.rot = vector3f_zero();
	attr.box = AABB();
	ResetPos();
}

Entity::~Entity()
{

}

void Entity::SetSize(vec2 size)
{
	attr.size = size;
}

void Entity::Move(const vec3& pos)
{
	vec3 oldPos = pos;
	vec3 newPos = pos;

	std::vector<AABB> &aabbs = m_Level.GetCubes(attr.box.Expand(pos));

	for (AABB& aabb : aabbs)
		newPos.x = aabb.ClipXCollide(attr.box, newPos.x);
	attr.box.Move({newPos.x, 0.0f, 0.0f});

	for (AABB& aabb : aabbs)
		newPos.y = aabb.ClipYCollide(attr.box, newPos.y);
	attr.box.Move({ 0.0f, newPos.y, 0.0f });

	for (AABB& aabb : aabbs) 
		newPos.z = aabb.ClipZCollide(attr.box, newPos.z);
	attr.box.Move({ 0.0f, 0.0f, newPos.z });

	attr.isGround = (oldPos.y != newPos.y) && (oldPos.y < 0.0f);

	vec3 delta = vector3f_sub_vec(&newPos, &oldPos);
	if (delta.x != 0.0f)
		attr.motion.x = 0.0f;

	if (delta.y != 0.0f)
		attr.motion.y = 0.0f;

	if (delta.z != 0.0f)
		attr.motion.z = 0.0f;

	attr.pos = { (attr.box.p0.x + attr.box.p1.x) / 2.0f,
				  attr.box.p0.y + attr.heightOffset,
			     (attr.box.p0.z + attr.box.p1.z) / 2.0f };
}

void Entity::MoveRelative(vec2 a, float speed)
{
	float dis = vector2f_magnitude(&a);
	float s = sin(math_rad(attr.rot.x));
	float c = cos(math_rad(attr.rot.x));
	if (dis >= 0.01f) {
		dis = speed / sqrt(dis);
		a = vector2f_mult_scalar(&a, dis);
		attr.motion.x += a.x * c - a.y * s;
		attr.motion.z += a.y * c + a.x * s;
	}
}

void Entity::ResetPos()
{
	vec3 newPos;
	ivec3 Size = m_Level.GetSize();
	newPos.x = (float)(rand() % Size.x + 1);
	newPos.y = (float)(Size.y + 3);
	newPos.z = (float)(rand() % Size.z + 1);
	SetPos(newPos);
}

void Entity::SetPos(const vec3& newPos)
{
	attr.pos = newPos;
	attr.oldPos = newPos;

	/* Calculate new AABB */
	vec3 p0 = vector3f_component(newPos.x - attr.size.x, newPos.y - attr.size.y, newPos.z - attr.size.x);
	vec3 p1 = vector3f_component(newPos.x + attr.size.x, newPos.y + attr.size.y, newPos.z + attr.size.x);
	attr.box = AABB(p0, p1);
}
