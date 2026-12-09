#include "DeferredPass.h"

namespace ultraviolet
{
	DeferredPass::DeferredPass(int width, int height) :
		Output{
			TextureSettings::GetDefaultFramebufferSettings(width, height),
			FramebufferAttachment::Color
		},
		Shader{
			"assets/shaders/passes/Pass.vert",
			"assets/shaders/passes/Shading.frag"
		},
		ClearColor{ 0.0f }
	{
		
	}

	DeferredPass::DeferredPass(std::pair<int, int> size) :
		DeferredPass{ size.first, size.second }
	{

	}

	void DeferredPass::Execute(const RenderPassInfo& info)
	{
		Shader.Use();

		Shader.Set("u_Diffuse", 0);
		Shader.Set("u_SpecularShininess", 1);
		Shader.Set("u_Normal", 2);
		Shader.Set("u_Position", 3);

		for (const RenderTarget& target : info.ColorAttachments)
			target.Texture->Bind(target.Attachment);

		Output.Bind();

		::glClearColor(ClearColor.r, ClearColor.g, ClearColor.b, ClearColor.a);
		::glClear(GL_COLOR_BUFFER_BIT);

		Draw();
	}
}