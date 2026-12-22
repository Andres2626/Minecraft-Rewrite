#include "Player/Player.h"

#include "GameProperties.h"
#include "Level/Level.h"

#include <App/Input.h>
#include <App/Application.h>
#include <Graphics/Camera/Ray.h>
#include <Utils/Util.h>

#include <algorithm>

using namespace MC;
using namespace App;

Player::Player(Level &level)
	: Entity(level), Cam({ 0.0f, 0.0f, 0.0f })
{
    m_MouseSwap = false;
    m_MouseLeft = false;
    m_MouseRight = false;
    m_RayState = false;
    m_SelectedBlock = BlockType::ROCK;
    m_HitResult = {};
    m_VP = {};
    attr.isGround = false;
	attr.isDead = false;
	attr.heightOffset = 1.62f;
	attr.motion = vector3f_zero();
	attr.rot = vector3f_zero();
    
	WindowProperties &pr = Application::Get().GetContext().WinProps;
	float x = (float)pr.width;
	float y = (float)pr.height;
	Cam.aspect = x / y;
	Cam.fov = 70.0f;
	Cam.near = 0.05f;
	Cam.far = 1000.0f;
	Cam.Update();

	/* create selector renderer */
	m_Sel = std::make_unique<Selector>();
	m_Shader = &ShaderManager::Get("selector");
	ResetPos();
}

Player::~Player() 
{

}

void Player::UpdateCamera(float alpha, float seconds)
{
	PROFILE_FUNCTION();
	vec3 p = vector3f_lerp(&attr.oldPos, &attr.pos, alpha);
	Cam.vec.position = p;
	Cam.Update();
    
    mat4 V = Cam.GetView();
	mat4 P = Cam.GetProjection();
	m_VP = matrix4f_mult_mat(&P, &V);
}

void Player::Move(const vec3 &pos) 
{
	Entity::Move(pos);
}

void Player::MoveRelative(vec2 a, float speed) 
{
	Entity::MoveRelative(a, speed);
}

void Player::MouseMove(vec2 pos)
{
	/* set mouse sensibility */
	vec2 p = vector2f_mult_scalar(&pos, 0.2f);
	float y = m_MouseSwap ? -p.y : p.y;
	vec3 u = vector3f_component(p.x, y, 0.0f);
	Cam.vec.rotation = vector3f_add_vec(&Cam.vec.rotation, &u);
	Cam.vec.rotation.y = std::clamp(Cam.vec.rotation.y, -89.0f, 89.0f);
	attr.rot = Cam.vec.rotation;
}

bool Player::Raycast(const vec3 &org, const vec3 &dir, Hitresult &ret)
{
	vec3 d = dir;
	vec3 lpoint = org;
	ivec3 lblock = vector3f_floor(&org);
	Ray camray;

	for (float t = 0.0f; t < 5.0f; t += 0.1f) {
		/* get point by parametric equation f(t) = dir * t + pos */
		vec3 equation = camray.GetRay(t, org, d);

		/* impact block */
		ivec3 blockpos = vector3f_floor(&equation);

		if (!vector3i_is_equal(&blockpos, &lblock) && (m_Level.GetBlockType(blockpos) != BlockType::AIR)) {
			ivec3 normal = vector3i_sub_vec(&lblock, &blockpos);

			/* obtain block face normal */
			ivec3 z = vector3i_zero();
			if (vector3i_is_equal(&normal, &z)) {
				vec3 ad = vector3f_abs(&d);

				if (ad.x >= ad.y && ad.x >= ad.z)
					normal = vector3i_component((dir.x > 0) ? -1 : 1, 0, 0);
				else if (ad.y >= ad.x && ad.y >= ad.z)
					normal = vector3i_component(0, (dir.y > 0) ? -1 : 1, 0);
				else
					normal = vector3i_component(0, 0, (dir.z > 0) ? -1 : 1);
			}

			ret.block = blockpos;
			ret.dis = t;
			ret.face = normal;
			ret.point = equation;

			return true;
		}

		lpoint = equation;
		lblock = blockpos;
	}

	return false;
}

void Player::Update() 
{
	attr.oldPos = attr.pos;
	vec2 a = vector2f_component(0.0f, 0.0f);
	float hspeed;

	if (Input::IsKeyPressed(MC_KEY_R))
		ResetPos();
	if (Input::IsKeyPressed(MC_KEY_W))
		a.x++;
	if (Input::IsKeyPressed(MC_KEY_S))
		a.x--;
	if (Input::IsKeyPressed(MC_KEY_A))
		a.y--;
	if (Input::IsKeyPressed(MC_KEY_D))
		a.y++;
	if (Input::IsKeyPressed(MC_KEY_SPACE) && attr.isGround)
		attr.motion.y = 0.5f;

	/* calculate player horizontal speed */
	hspeed = attr.isGround ? 0.1f : 0.02f;
	MoveRelative(a, hspeed);

	attr.motion.y -= 0.08f; /* gravity speed */

	Move(attr.motion);

	attr.motion.x *= 0.91f;
	attr.motion.y *= 0.98f;
	attr.motion.z *= 0.91f;

	if (attr.isGround) {
		attr.motion.x *= 0.7f;
		attr.motion.z *= 0.7f;
	}
}

void Player::ResetPos() 
{
	vec3 newPos;
	ivec3 Size = m_Level.GetSize();

	/* Calculate new player position */
	newPos.x = (float)(rand() % Size.x + 1);
	newPos.y = (float)(Size.y + 10);
	newPos.z = (float)(rand() % Size.z + 1);

	/* Restore player position */
	SetPos(newPos);
}

void Player::SetPos(const vec3 &newPos) 
{
	/* Set player vectors */
	attr.pos = newPos;
    attr.oldPos = newPos;
	Cam.vec.position = newPos;

	/* Calculate new AABB */
	vec3 p0 = vector3f_component(newPos.x - attr.size.x, newPos.y - attr.size.y, newPos.z - attr.size.x);
	vec3 p1 = vector3f_component(newPos.x + attr.size.x, newPos.y + attr.size.y, newPos.z + attr.size.x);
	attr.box = AABB(p0, p1);

	Cam.Update();
}

void Player::UpdateRayCast()
{
	vec3 ray = Cam.vec.front;
	vec3 org = Cam.vec.position;
	m_RayState = Raycast(org, ray, m_HitResult);
}

void Player::RenderPick(float time)
{
	PROFILE_FUNCTION();   
	m_Shader->Bind();
	m_Shader->SetUniform("s_VP", GetVP());

	if (!m_RayState)
		return;

	/* Render player selector */
	m_Sel->SetHit(m_HitResult);
	m_Sel->Render(Cam, m_Shader, time);
}

void Player::Pick()
{
	if (!m_RayState)
		return;

	/* Get mouse button status */
	bool left = Input::IsMouseButtonPressed(MC_MOUSE_BUTTON_1);
	bool right = Input::IsMouseButtonPressed(MC_MOUSE_BUTTON_2);

	/* Avoid click spam */
	if (left && !m_MouseLeft) {
		ivec3 u = vector3i_add_vec(&m_HitResult.block, &m_HitResult.face);
		m_Level.SetTile(u, m_SelectedBlock); /* set block */
	}

	if (right && !m_MouseRight)
		m_Level.DestroyBlock(m_HitResult.block);
		
	/* Update mouse state */
	m_MouseLeft = left;
	m_MouseRight = right;
}

mat4 Player::GetVP()
{
    return m_VP;
}