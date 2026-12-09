#include <glad/glad.h>

#include "BloomPass.h"

namespace ultraviolet
{
	BloomPass::BloomPass(int width, int height) :
		Output{
			TextureSettings::GetDefaultFramebufferSettings(width, height),
			FramebufferAttachment::Color
		},
		m_DownsampleFramebuffers{
			Framebuffer{ TextureSettings::GetDefaultFramebufferSettings(width / 2, height / 2), FramebufferAttachment::Color },
			Framebuffer{ TextureSettings::GetDefaultFramebufferSettings(width / 4, height / 4), FramebufferAttachment::Color },
			Framebuffer{ TextureSettings::GetDefaultFramebufferSettings(width / 8, height / 8), FramebufferAttachment::Color },
		},
		m_UpsampleFramebuffers{
			Framebuffer{ TextureSettings::GetDefaultFramebufferSettings(width / 4, height / 4), FramebufferAttachment::Color },
			Framebuffer{ TextureSettings::GetDefaultFramebufferSettings(width / 2, height / 2), FramebufferAttachment::Color },
			Framebuffer{ TextureSettings::GetDefaultFramebufferSettings(width, height), FramebufferAttachment::Color },
		},
		m_DownsampleShader{
			"assets/shaders/passes/Pass.vert",
			"assets/shaders/passes/Downsample.frag"
		},
		m_UpsampleShader{
			"assets/shaders/passes/Pass.vert",
			"assets/shaders/passes/Upsample.frag"
		}
	{

	}

	BloomPass::BloomPass(std::pair<int, int> size) :
		BloomPass{ size.first, size.second }
	{

	}

	void BloomPass::Execute(const RenderPassInfo& info)
	{
		assert(info.ColorAttachments.size() == 1 && "more than one color attachment passed to bloom pass!");

		m_DownsampleShader.Use();
		m_DownsampleShader.Set("u_Input", 0);

		const RenderTarget& target{ info.ColorAttachments[0] };
		target.Texture->Bind(target.Attachment);

		std::pair<int, int> resolution{ target.Texture->GetSize() };
		m_DownsampleShader.Set("u_Resolution", glm::vec2{ resolution.first, resolution.second });

		for (Framebuffer& framebuffer : m_DownsampleFramebuffers)
		{
			framebuffer.Bind();

			std::pair<int, int> size{ framebuffer.Buffers[0].GetSize() };
			::glViewport(0, 0, size.first, size.second);
			Draw();

			framebuffer.Buffers[0].Bind();

			resolution = framebuffer.Buffers[0].GetSize();
			m_DownsampleShader.Set("u_Resolution", glm::vec2{ resolution.first, resolution.second });
		}

		m_UpsampleShader.Use();

		for (Framebuffer& framebuffer : m_UpsampleFramebuffers)
		{
			framebuffer.Bind();

			std::pair<int, int> size{ framebuffer.Buffers[0].GetSize() };
			::glViewport(0, 0, size.first, size.second);
			Draw();

			framebuffer.Buffers[0].Bind();
		}

		::glBindFramebuffer(GL_READ_FRAMEBUFFER, m_UpsampleFramebuffers[m_UpsampleFramebuffers.size() - 1].GetID());
		::glBindFramebuffer(GL_DRAW_FRAMEBUFFER, Output.GetID());

		std::pair<int, int> size{ Output.Buffers[0].GetSize() };
		::glBlitFramebuffer(0, 0, size.first, size.second, 0, 0, size.first, size.second, GL_COLOR_BUFFER_BIT, GL_LINEAR);
	}

	void BloomPass::AddToImGui()
	{
		
		Output.AddToImGui();
	}
}