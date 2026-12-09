#include <glad/glad.h>

#include "IRenderPass.h"

namespace ultraviolet
{
	IRenderPass::IRenderPass() :
		m_ScreenQuad{ Mesh::CreateScreenQuad() }
	{

	}

	IRenderPass::IRenderPass(IRenderPass&& other) noexcept :
		m_ScreenQuad{ std::move(other.m_ScreenQuad) }
	{

	}

	IRenderPass& IRenderPass::operator=(IRenderPass&& other) noexcept
	{
		if (this == &other)
			return *this;

		m_ScreenQuad = std::move(other.m_ScreenQuad);

		return *this;
	}

	void IRenderPass::Draw() const
	{
		m_ScreenQuad.Bind();

		::glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_ScreenQuad.GetIndexCount()), GL_UNSIGNED_INT, nullptr);
	}
}