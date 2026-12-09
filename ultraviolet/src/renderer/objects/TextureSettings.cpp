#include "TextureSettings.h"

namespace ultraviolet
{
	{
		return TextureSettings{
			.InternalFormat = TextureInternalFormat::Rgba16f,
			.Format = TextureFormat::Rgba,
			.MinFiltering = TextureFilter::Linear,
			.MagFiltering = TextureFilter::Linear,
			.BorderColor = { 0.0f, 0.0f, 0.0f, 0.0f }
		};
	}

	TextureSettings TextureSettings::GetDefaultFramebufferSettings(std::pair<int, int> size)
	{
		return GetDefaultFramebufferSettings(size.first, size.second);
	}
}