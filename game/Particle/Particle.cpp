#include "Particle/Particle.h"

#include <math.h>

static float NormRand()
{
	return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

Particle::Particle(Level &level, const vec3 &pos, const vec3 &motion, u32t tex)
	: Entity(level)
{
	m_Tex = tex;
	SetSize(vector2f_component(0.2f, 0.2f));
	attr.heightOffset = attr.size.y / 2.0f;

	SetPos(pos);
	vec3 u = vector3f_scalar((NormRand() * 2.0f - 1.0f) * 0.4f);
	attr.motion = vector3f_add_vec(&motion, &u);
	attr.speed = (NormRand() + NormRand() + 1.0f) * 0.15f;

	float distance = sqrt(attr.motion.x * attr.motion.x + attr.motion.y * attr.motion.y + attr.motion.z * attr.motion.z);
	attr.motion.x = attr.motion.x / distance * attr.speed * 0.7f;
	attr.motion.y = attr.motion.y / distance * attr.speed;
	attr.motion.z = attr.motion.z / distance * attr.speed * 0.7f;
	m_TextureOff = vector2f_component(NormRand() * 3.0f, NormRand() * 3.0f);
}

Particle::~Particle()
{
}

void Particle::Update()
{
	attr.oldPos = attr.pos;

	if (NormRand() < 0.1f)
		attr.isDead = true;

	attr.motion.y -= 0.06f;

	Move(attr.motion);
	attr.motion = vector3f_mult_scalar(&attr.motion, 0.98f);

	if (attr.isGround) {
		attr.motion.x *= 0.7f;
		attr.motion.z *= 0.7f;
	}
}
