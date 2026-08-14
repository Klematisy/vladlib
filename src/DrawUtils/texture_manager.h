#pragma once

#include <unordered_map>

#include "GraphicsAPI/common.h"
#include "GraphicsAPI/graphics_api.h"
#include "texture_atlas.h"
#include "environment.h"

VLADLIB_NAMESPACE_OPEN

class TextureParamHasher {
public:
    size_t operator()(const GAPI::TextureParameters& params) const noexcept;
};

class TextureManager {
PUBLIC
    TextureManager(u32 w, u32 h) : r_Width(w), r_Height(h) {}
    u0 RegisterAtlas(const GAPI::TextureParameters& tp);
    TexInfoConstRef GetTextureInformation(const GAPI::ImageInfo& info);
    u0 RegisterTextureInstance(const GAPI::ImageInfo* info, const GAPI::ITexture* instance);
    const GAPI::ITexture* GetTextureObject(const GAPI::ImageInfo& info);

READONLY
    u32 r_Width = 0;
    u32 r_Height = 0;
PRIVATE
    std::unordered_map<GAPI::TextureParameters, std::shared_ptr<TextureAtlas>, TextureParamHasher> m_Atlases;
    std::unordered_map<const GAPI::ImageInfo*, const GAPI::ITexture*> m_Textures;
};

VLADLIB_NAMESPACE_CLOSE
