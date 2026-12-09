#pragma once

#include "RenderPassInfo.h"
#include "../mesh/Mesh.h"

namespace ultraviolet
{
	class IRenderPass
	{
	public:
		IRenderPass();
		
		IRenderPass(const IRenderPass&) = delete;
		IRenderPass& operator=(const IRenderPass&) = delete;
		IRenderPass(IRenderPass&& other) noexcept;
		IRenderPass& operator=(IRenderPass&& other) noexcept;
		
		virtual ~IRenderPass() = default;

		virtual void Execute(const RenderPassInfo& info) = 0;

	protected:
		void Draw() const;

	private:
		Mesh m_ScreenQuad;
	};
}