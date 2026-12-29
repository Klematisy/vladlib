#include "frame_buffer.h"
#include "vladlib/GraphicsAPI/graphics_api.h"

VLADLIB_NAMESPACE_USING;

u0 FrameBaker::Init()
{
    image.Init(1, 1, 1, Range());
    m_FB = gapi::createFramebuffer();
    m_RB = gapi::createRenderbuffer();
    m_Texture = gapi::createTexutreArray(1, 1, 1, {});
    m_RB->Init(image.r_Width, image.r_Height, gapi::INTERNAL_FORMAT::DEPTH24_STENCIL8);
    gapi::AttachFramebufferToRenderbuffer(*m_FB, *m_RB, gapi::INTERNAL_FORMAT::DEPTH_STENCIL_ATTACHMENT);
    gapi::AttachTextureArrayToFramebuffer(*m_FB, *m_Texture, gapi::INTERNAL_FORMAT::COLOR_ATTACHMENT0, 0);
}

void FrameBaker::syncTextureWithImage() {
    if (image.texParams != m_Texture->r_TexParameters ||
        image.r_Width != m_Texture->r_Width           ||
        image.r_Height != m_Texture->r_Height)
    {
        m_RB->Init(image.r_Width, image.r_Height, gapi::INTERNAL_FORMAT::DEPTH24_STENCIL8);
        m_Texture->Init(image.r_Width, image.r_Height, 1, image.texParams);
    }
}

void FrameBaker::StartBake() {
    m_FB->Bind();
}

void FrameBaker::EndBake() {
    m_FB->UnBind();
}
