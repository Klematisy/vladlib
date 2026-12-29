#include "texture_manager.h"

#include "vladlib/GraphicsAPI/graphics_api.h"
#include "logger.h"

VLADLIB_NAMESPACE_USING;

size_t TextureParamHasher::operator()(const gapi::TextureParameters& params) const noexcept {
    std::string p;
    p += std::to_string((int) params.wrapT);
    p += std::to_string((int) params.wrapS);
    p += std::to_string((int) params.magFilter);
    p += std::to_string((int) params.minFilter);

    return std::stoi(p);
}

u0 TextureManager::RegisterAtlas(const gapi::TextureParameters& tp) {
    if (m_Atlases.find(tp) != m_Atlases.cend()) {
        LOGWARN("Texture Manager: The texture Atlas with this parameters already registered");
        return;
    }

    m_Atlases[tp] = std::make_shared<TextureAtlas>(createTexutreArray(r_Width, r_Height, 16, tp));
}

u0 TextureManager::RegisterTextureInstance(const gapi::ImageInfo* info, const gapi::ITexture* instance) {
    m_Textures[info] = instance;
}

TexInfoConstRef TextureManager::GetTextureInformation(const gapi::ImageInfo& info) {
    if (!info.r_Bitmap.data) {
        return {};
    }

    if (m_Atlases.find(info.texParams) == m_Atlases.cend()) {
        RegisterAtlas(info.texParams);
    }

    return m_Atlases[info.texParams]->GetTexInfo(&info);
}

const gapi::ITexture* TextureManager::GetTextureObject(const gapi::ImageInfo& info) {
    if (!info.r_Bitmap.data) {
        if (m_Textures.find(&info) == m_Textures.cend()) {
            LOGWARN("Texture Manager: The texture object didn't found");
        }
        return m_Textures[&info];
    }

    return m_Atlases[info.texParams]->GetTextureObject();
}
