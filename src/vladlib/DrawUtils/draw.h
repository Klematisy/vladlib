#pragma once

#include <memory>
#include <stack>

#include "camera.h"

#include "vladlib/GraphicsAPI/common.h"
#include "vladlib/GraphicsAPI/graphics_api.h"
#include "vladlib/GraphicsAPI/window.h"
#include "texture_manager.h"
#include "frame_buffer.h"
#include "shader.h"

#include "vladlib/GraphicsAPI/graphics_api_types.h"

VLADLIB_NAMESPACE_OPEN

class SceneRenderer {
PUBLIC
    u0 Init(gapi::WindowPTR& window);

    u0 StartDraw();
    u0 EndDraw();
    u0 DrawEntity(const Entity& e);

    u0 SetCamera(Camera* cam);
    Camera* GetCamera() const;

    u0 RegisterFrameBaker(const FrameBaker& fm);
    u0 StartBake(FrameBaker& fm);
    u0 EndBake();
PRIVATE
    u0 _FlushBatch();
PRIVATE
    gapi::ImageInfo m_StandardTex;
    Shader m_BaseShader;

    TextureManager m_TexManager {3000, 3000};
    gapi::RenderItem m_Item;

    Camera* m_Camera = nullptr;
    gapi::Window* m_Window = nullptr;

    gapi::RendererPTR m_Renderer;
    std::stack<std::pair<FrameBaker*, Rectanglei>> m_FrameBakers;
};

VLADLIB_NAMESPACE_CLOSE
