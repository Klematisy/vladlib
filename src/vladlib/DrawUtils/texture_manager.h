#pragma once

#include <unordered_map>

#include "vladlib/GraphicsAPI/common.h"
#include "vladlib/GraphicsAPI/graphics_api.h"
#include "vladlib/environment.h"
#include "texture_atlas.h"

VLADLIB_NAMESPACE_OPEN

class TextureParamHasher {
public:
    size_t operator()(const gapi::TextureParameters& params) const noexcept;
};

class TextureManager {
PUBLIC
    TextureManager(u32 w, u32 h) : r_Width(w), r_Height(h) {}
    u0 RegisterAtlas(const gapi::TextureParameters& tp);
    TexInfoConstRef GetTextureInformation(const gapi::ImageInfo& info);
    u0 RegisterTextureInstance(const gapi::ImageInfo* info, const gapi::ITexture* instance);
    const gapi::ITexture* GetTextureObject(const gapi::ImageInfo& info);

READONLY
    u32 r_Width = 0;
    u32 r_Height = 0;
PRIVATE
    std::unordered_map<gapi::TextureParameters, std::shared_ptr<TextureAtlas>, TextureParamHasher> m_Atlases;
    std::unordered_map<const gapi::ImageInfo*, const gapi::ITexture*> m_Textures;
};

VLADLIB_NAMESPACE_CLOSE
