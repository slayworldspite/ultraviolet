#include "TextureSettings.h"

namespace ultraviolet
{
	TextureSettings TextureSettings::GetDefaultFramebufferSettings(int width, int height)
	{
		return TextureSettings{
			.Width = width,
			.Height = height,
			.InternalFormat = TextureInternalFormat::Rgba16f,
			.Format = TextureFormat::Rgba,
			.MinFiltering = TextureFilter::Linear,
			.MagFiltering = TextureFilter::Linear,
			.Wrap = TextureWrap::ClampToEdge,
			.BorderColor = { 0.0f, 0.0f, 0.0f, 0.0f }
		};
	}

	TextureSettings TextureSettings::GetDefaultFramebufferSettings(std::pair<int, int> size)
	{
		return GetDefaultFramebufferSettings(size.first, size.second);
	}
}