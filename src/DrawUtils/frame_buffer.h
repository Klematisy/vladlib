#pragma once

#include <memory>
#include <array>
#include "GraphicsAPI/common.h"
#include "GraphicsAPI/graphics_api.h"
#include "texture_atlas.h"
#include "entity.h"

#include "GraphicsAPI/window.h"
#include "DrawUtils/texture_atlas.h"

VLADLIB_NAMESPACE_OPEN

class FrameBaker {
    friend class SceneRenderer;
PUBLIC
    u0 Init();

    gapi::ImageInfo image;
PRIVATE
    u0 syncTextureWithImage();
    u0 StartBake();
    u0 EndBake();

    gapi::FramebufferPTR m_FB;
    gapi::RenderbufferPTR m_RB;
    gapi::TextureArrayPTR m_Texture;
};

VLADLIB_NAMESPACE_CLOSE
