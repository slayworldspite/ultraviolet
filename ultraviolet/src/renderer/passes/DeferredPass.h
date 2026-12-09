#pragma once

#include <utility>

#include <glm/vec4.hpp>

#include "IRenderPass.h"
#include "../objects/Framebuffer.h"
#include "../Shader.h"

namespace ultraviolet
{
	class DeferredPass : public IRenderPass
	{
	public:
		Framebuffer Output;
		Shader Shader;
		glm::vec4 ClearColor;

	public:
		DeferredPass(int width, int height);
		DeferredPass(std::pair<int, int> size);
		
		DeferredPass(const DeferredPass&) = delete;
		DeferredPass& operator=(const DeferredPass&) = delete;
		DeferredPass(DeferredPass&& other) noexcept = default;
		DeferredPass& operator=(DeferredPass&& other) noexcept = default;
		
		virtual ~DeferredPass() = default;

		virtual void Execute(const RenderPassInfo& info) override;
	};
}