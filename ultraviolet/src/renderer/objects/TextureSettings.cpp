#include "TextureSettings.h"

namespace ultraviolet
{
	TextureSettings TextureSettings::GetDefaultFramebufferSettings()
	{
		return TextureSettings{
			.Width = window.GetWindowSize().first,
			.Height = window.GetWindowSize().second,
			.InternalFormat = TextureInternalFormat::Rgba16f,
			.Format = TextureFormat::Rgba,
			.MinFiltering = TextureFilter::Linear,
			.MagFiltering = TextureFilter::Linear,
			.Wrap = TextureWrap::ClampToBorder,
			.BorderColor = { 0.0f, 0.0f, 0.0f, 0.0f }
		};
	}
}