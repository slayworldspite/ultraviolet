#pragma once

#include <array>

#include "IRenderPass.h"
#include "../objects/Framebuffer.h"
#include "../Shader.h"

namespace
{
	static constexpr size_t c_FramebufferCount{ 3 };
}

namespace ultraviolet
{
	class BloomPass : public IRenderPass
	{
	public:
		Framebuffer Output;

	public:
		BloomPass(int width, int height);
		BloomPass(std::pair<int, int> size);

		virtual void Execute(const RenderPassInfo& info) override;

		void AddToImGui();

	private:
		std::array<Framebuffer, c_FramebufferCount> m_DownsampleFramebuffers;
		std::array<Framebuffer, c_FramebufferCount> m_UpsampleFramebuffers;
		Shader m_DownsampleShader;
		Shader m_UpsampleShader;
	};
}