#include "Player/Selector.h"

Selector::Selector() 
{
	VertexLayout VL;
	MeshData buff;

	VL.AddAttribute<vec3>(SHADER_VERTEX_BIT, sizeof(Vertex), (void*)offsetof(Vertex, pos));
	m_Mesh = std::make_unique<Mesh>(VL);

	int count = (int)buff.vertices.size();
	buff.vertices.push_back({ { 0.0f, 0.0f, 0.0f } });
	buff.vertices.push_back({ { 1.0f, 0.0f, 0.0f } });
	buff.vertices.push_back({ { 1.0f, 0.0f, 1.0f } });
	buff.vertices.push_back({ { 0.0f, 0.0f, 1.0f } });
	MeshFactory::AddIndices(buff, count);

	m_Mesh->Bind();
	m_Mesh->Build(&buff);
	m_Mesh->Unbind();
}

Selector::~Selector() 
{
	
}

void Selector::SetHit(const Hitresult& hit) 
{
	m_Hit = hit;
}

void Selector::Render(Camera& cam, Shader* shader, float millis) 
{
	mat4 model = matrix4f_identity();
	mat4 rot = matrix4f_identity();

	/*
	 * separate the vertices of the block selector a little to avoid
	 * z-fighting
	 */
	const float s = 0.002f;

	/*
	 * To avoid adding the block position directly to the selector 
	 * buffer, the model matrix is used instead to rotate and translate 
	 * the selector to the block and the desired face.
	 */
    vector3f offset = vector3f_scalar(s);
    vector3f block = vector3f_vector3i(&m_Hit.block);
    vector3f face = vector3f_vector3i(&m_Hit.face);

    if (vector3i_is_equal(&m_Hit.face, &vector3i_backward))
    {
        rot = matrix4f_rotate(&rot, math_rad(-90.0f), &vector3f_right);
        vector3f pos = vector3f_sub_vec(&block, &offset);
        model = matrix4f_translate(&model, &pos);
        model = matrix4f_mult_mat(&model, &rot);
    }
    else if (vector3i_is_equal(&m_Hit.face, &vector3i_forward))
    {
        rot = matrix4f_rotate(&rot, math_rad(-90.0f), &vector3f_right);
        vector3f pos = vector3f_add_vec(&block, &face);
        pos = vector3f_add_vec(&pos, &offset);
        model = matrix4f_translate(&model, &pos);
        model = matrix4f_mult_mat(&model, &rot);
    }
    else if (vector3i_is_equal(&m_Hit.face, &vector3i_left))
    {
        rot = matrix4f_rotate(&rot, math_rad(90.0f), &vector3f_forward);
        vector3f pos = vector3f_sub_vec(&block, &offset);
        model = matrix4f_translate(&model, &pos);
        model = matrix4f_mult_mat(&model, &rot);
    }
    else if (vector3i_is_equal(&m_Hit.face, &vector3i_right))
    {
        rot = matrix4f_rotate(&rot, math_rad(90.0f), &vector3f_forward);
        vector3f pos = vector3f_add_vec(&block, &face);
        pos = vector3f_add_vec(&pos, &offset);
        model = matrix4f_translate(&model, &pos);
        model = matrix4f_mult_mat(&model, &rot);
    }
    else if (vector3i_is_equal(&m_Hit.face, &vector3i_up))
    {
        vector3f pos = vector3f_add_vec(&block, &face);
        pos = vector3f_add_vec(&pos, &offset);
        model = matrix4f_translate(&model, &pos);
    }
    else if (vector3i_is_equal(&m_Hit.face, &vector3i_down))
    {
        vector3f pos = vector3f_sub_vec(&block, &offset);
        model = matrix4f_translate(&model, &pos);
    }

	shader->SetUniform("s_M", model);
	shader->SetUniform("s_Timer", millis);

	Renderer::Enable(GL_BLEND);
	Renderer::BlendFunc(BlendValue::SRC_ALPHA, BlendValue::ONE_MINUS_SRC_ALPHA);

	m_Mesh->Render();

	Renderer::Disable(GL_BLEND);
}