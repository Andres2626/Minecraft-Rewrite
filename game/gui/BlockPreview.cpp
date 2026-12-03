#include "gui/BlockPreview.h"

#include <Utils/Util.h>

#include <lib/logger/log.h>

BlockPreview::BlockPreview()
{
	VertexLayout VL;
	VL.AddAttribute<vec3>(SHADER_VERTEX_BIT, sizeof(Vertex), (void*)offsetof(Vertex, pos));
	VL.AddAttribute<vec3>(SHADER_COLOR_BIT, sizeof(Vertex), (void*)offsetof(Vertex, color));
	VL.AddAttribute<vec2>(SHADER_TEX_BIT, sizeof(Vertex), (void*)offsetof(Vertex, uv));
	m_Mesh = std::make_unique<Mesh>(VL);
	m_BPShader = &ShaderManager::Get("hud2");
}

BlockPreview::~BlockPreview()
{
}

void BlockPreview::Build(Player *player)
{
	if (!player) {
		mc_fatal("invalid player pointer");
		return;
	}

	MeshData buff;

	m_SelectedBlock = &BlockManager::GetBlockType(player->GetSelectedBlock());
	if (m_SelectedBlock->GetBlockFlags().RenderInstance)
		return; /* Use BlockModel instead of mesh */

	for (int i = 0; i < 6; i++) {
		AddFace(buff, (Face)i, *m_SelectedBlock);
	}

	m_Mesh->Bind();
	m_Mesh->Build(&buff);
	m_Mesh->Unbind();
}

void BlockPreview::AddFace(MeshData &buff, Face f, Block& t)
{
	mc_assert(((int)f >= 0 && (int)f <= 5), "invalid block face");
	int count = (int)buff.vertices.size();

	vec2 uv = { 0.0f, 0.0f };
	BlockModel &model = static_cast<BlockModel&>(ModelManager::GetModelType(ModelType::BLOCK));
	ivec3 *quad = model.GetBlockFace(f);

	switch (f)
	{
	case Face::FRONT:
		uv = t.front;
		break;
	case Face::BACK:
		uv = t.back;
		break;
	case Face::LEFT:
		uv = t.left;
		break;
	case Face::RIGHT:
		uv = t.right;
		break;
	case Face::BOTTOM:
		uv = t.bottom;
		break;
	case Face::TOP:
		uv = t.top;
		break;
	default:
		return;
	}

	vec2 u0 = vector2f_component(0, UV_COORD);
	vec2 u1 = vector2f_component(UV_COORD, UV_COORD);
	vec2 u2 = vector2f_component(UV_COORD, 0);

	vec2 uvs[] = {
		vector2f_add_vec(&uv, &u0),
		vector2f_add_vec(&uv, &u1),
		vector2f_add_vec(&uv, &u2),
		uv
	};

	Vertex v0 = { vector3f_vector3i(&quad[0]), vector3f_scalar(1.0f), uvs[0] };
	Vertex v1 = { vector3f_vector3i(&quad[1]), vector3f_scalar(1.0f), uvs[1] };
	Vertex v2 = { vector3f_vector3i(&quad[2]), vector3f_scalar(1.0f), uvs[2] };
	Vertex v3 = { vector3f_vector3i(&quad[3]), vector3f_scalar(1.0f), uvs[3] };

	MeshFactory::AddQuad(buff, v0, v1, v2, v3);
	MeshFactory::AddIndices(buff, count);
}

void BlockPreview::Render(vec2 winsize, Texture *tex, OrthographicCamera *cam)
{
	vec3 pos = vector3f_component(0.0f, 0.0f, -200.0f);
	vec3 sz = vector3f_component(winsize.x - 16.0f, winsize.y - 16.0f, 0.0f);
	vec3 scale = vector3f_scalar(16.0f);
	vec3 p0 = vector3f_component(1.5f, -0.5f, -0.5f);
	vec3 p1 = vector3f_component(-2.0f, 0.0f, 0.0f);

	mat4 VM = matrix4f_identity();
	VM = matrix4f_translate(&VM, &pos);

	mat4 TileModel = matrix4f_identity();
	TileModel = matrix4f_translate(&TileModel, &sz);
	TileModel = matrix4f_scale(&TileModel, &scale);
	TileModel = matrix4f_rotate(&TileModel, math_rad(30.0f), &vector3f_right);
	TileModel = matrix4f_rotate(&TileModel, math_rad(45.0f), &vector3f_up);
	TileModel = matrix4f_translate(&TileModel, &p0);
	TileModel = matrix4f_translate(&TileModel, &p1);

	m_BPShader->Bind();
	mat4 P = cam->GetProjection();
	m_BPShader->SetUniform("s_VP", matrix4f_mult_mat(&P, &VM));
	m_BPShader->SetUniform("s_M", TileModel);

	/* render tile */
	tex->Bind(0);

	if (m_SelectedBlock->GetBlockFlags().RenderInstance) {
		IInstancedModel& model = static_cast<IInstancedModel&>(ModelManager::GetModelType(m_SelectedBlock->GetModelType()));
		model.Bind();
		Renderer::DrawElements(GL_TRIANGLES, model.GetIndexCount());
		model.Unbind();
	}
	else
		m_Mesh->Render();
}
