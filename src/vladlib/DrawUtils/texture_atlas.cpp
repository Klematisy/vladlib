#include <utility>
#include <mutex>

#include "texture_atlas.h"

template<class T>
using vec = std::vector<T>;

template<class KEY, class VALUE>
using map = std::unordered_map<KEY, VALUE>;

VLADLIB_NAMESPACE_OPEN

bool Slot::PushBack(const gapi::ImageInfo* texture) {
    if (m_Pen.x + texture->r_Width > m_W) {
        m_Pen.x = 0;
        m_Pen.y += m_MaxRowH;
        m_MaxRowH = 0;
    }

    if (m_Pen.y + texture->r_Width > m_H) {
        return false;
    }

    TexInfoPtr info = std::make_shared<TexInfo>();

    Rectanglef atlasBounds {
        (f32)m_Pen.x           / (f32) m_W,
        (f32)m_Pen.y           / (f32) m_H,
        (f32)texture->r_Width  / (f32) m_W,
        (f32)texture->r_Height / (f32) m_H,
    };

    m_Pen.x += texture->r_Width + 1;
    m_MaxRowH = std::max(m_MaxRowH, (u32) texture->r_Height);

    info->atlasBounds = atlasBounds;

    m_Textures[texture] = info;

    return true;
}

TexInfoPtr Slot::GetTexInfo(const gapi::ImageInfo* texture) const {
    const auto& iter = m_Textures.find(texture);

    if (iter == m_Textures.cend()) return nullptr;

    return iter->second;
}

u0 Slot::SetSlotSize(u32 w, u32 h) {
    m_W = w;
    m_H = h;
}

u32 Slot::GetSlotWidth() const { return m_W; }
u32 Slot::GetSlotHeight() const { return m_H; }





TextureAtlas::TextureAtlas(gapi::TextureArrayPTR textureObject)
        : m_TextureObject(std::move(textureObject))
{
    m_Slots.resize(m_TextureObject->r_Layers);
    for (auto& it : m_Slots)
        it.SetSlotSize(m_TextureObject->r_Width, m_TextureObject->r_Height);
}

TexInfoConstRef TextureAtlas::GetTexInfo(const gapi::ImageInfo* texture) {
//    if (!texture->GetBitmap()) { //TODO: подумать над этим
//        Logger::LogErr("Texture Atlas", "The texture doesn't exist!");
//        return m_SingleTexture;
//    }

    for (u32 i = 1; i < m_Slots.size(); i++) {
        auto& slot = m_Slots[i];

        if (auto info = slot.GetTexInfo(texture)) {
            return &info;
        } else if (slot.PushBack(texture)) {
            info = slot.GetTexInfo(texture);
            info->atlasSlot = i;

            const Rectanglef& ab = info->atlasBounds;

            auto* texArr = (gapi::TextureArray*) m_TextureObject.get();

            f32 w = texArr->r_Width;
            f32 h = texArr->r_Height;

            u32 x = std::round(ab.x * w);
            u32 y = std::round(ab.y * h);

            if (texture->r_Bitmap.data) {
                texArr->AddImage(*texture, x, y, i);
            }

            return &info;
        }
    }

    return &m_SingleTexture;
}

const gapi::TextureArray* TextureAtlas::GetTextureObject() const {
    return m_TextureObject.get();
}

VLADLIB_NAMESPACE_CLOSE
