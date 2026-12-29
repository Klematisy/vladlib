#include "glm/ext.hpp"

#include "draw.h"
#include "batch.h"
#include "vladlib/GraphicsAPI/common.h"
#include "vladlib/GraphicsAPI/graphics_api.h"
#include "logger.h"

VLADLIB_NAMESPACE_USING;

u0 SceneRenderer::Init(gapi::WindowPTR& window) {
    m_Renderer = gapi::createRenderer();
    m_BaseShader.Init();

    Range bitmap(4);
    std::memset(bitmap.data, 255, 4);
    m_StandardTex.Init(1, 1, 4, std::move(bitmap));

    m_TexManager.RegisterAtlas({.magFilter = gapi::TEXTURE_PARAM::NEAREST, .minFilter = gapi::TEXTURE_PARAM::NEAREST});
    m_TexManager.RegisterAtlas({.magFilter = gapi::TEXTURE_PARAM::LINEAR,  .minFilter = gapi::TEXTURE_PARAM::LINEAR});

    m_BaseShader.AddSrcFile(
        "resources/shaders/base_shader.glsl",
        gapi::SHADER_TYPE::VERTEX | gapi::SHADER_TYPE::FRAGMENT
    );
    m_BaseShader.Compile();

    m_Window = window.get();
}

u0 SceneRenderer::StartDraw() {
    m_Renderer->Clear(gapi::CLEAR_BUFFER_BIT::COLOR | gapi::CLEAR_BUFFER_BIT::DEPTH);
}

u0 SceneRenderer::EndDraw() {
    _FlushBatch();
    m_Window->SwapDrawingBuffer();
    m_Window->UpdateEventPull();

    // auto stats = m_Renderer->r_Stats;
    // LOGINF("Draw calls: " + std::to_string(stats.drawCalls));
}

u0 SceneRenderer::DrawEntity(const Entity& e) {
    const gapi::ShaderProgram* shaderProg = m_BaseShader.GetShaderProgram();
    const gapi::ImageInfo* imageInfo = &m_StandardTex;

    if (e.material.image) imageInfo = e.material.image;
    if (auto* sh = e.material.shader) {
        if (auto pr = sh->GetShaderProgram()) {
            shaderProg = pr;
        }
    }

    auto textureInstance = m_TexManager.GetTextureObject(*imageInfo);
    if (textureInstance != m_Item.texture || m_Item.shader != shaderProg) {
        _FlushBatch();
    }

    m_Item.texture = textureInstance;
    m_Item.shader = shaderProg;

    auto texInfo = m_TexManager.GetTextureInformation(*imageInfo);
    batchEntityToItem(e, texInfo, m_Item);
}

u0 SceneRenderer::SetCamera(Camera* cam) {
    _FlushBatch();
    m_Camera = cam;
}

Camera* SceneRenderer::GetCamera() const {
    return m_Camera;
}

u0 SceneRenderer::_FlushBatch() {
    if (m_Item.vertices.size() == 0) return;

    if (!m_Item.shader) return;
    if (!m_Item.texture) {
        LOGERR("Texture: Texture instance is empty!");
        assert(0);
    }

    m_Item.shader->SetInt("u_Texture", 0);
    m_Item.shader->SetMatrixFloat4("u_MVP", &m_Camera->CalculateVP()[0][0]);

    m_Renderer->Draw(m_Item);
    clearItem(m_Item);
}

u0 SceneRenderer::RegisterFrameBaker(const FrameBaker &fm) {
    m_TexManager.RegisterTextureInstance(&fm.image, fm.m_Texture.get());
}

u0 syncImageWithWindow(gapi::ImageInfo& im, gapi::Window& w) {
    if (im.r_Width != w.GetWidth() || im.r_Height != w.GetHeight()) {
        auto texParam = im.texParams;
        im.Init(w.GetWidth(), w.GetHeight(), 4, {});
        im.texParams = texParam;
    }
}

u0 SceneRenderer::StartBake(FrameBaker& fm) {
    _FlushBatch();

    m_FrameBakers.push({&fm, m_Window->GetViewport()});

    fm.syncTextureWithImage();

    fm.StartBake();
    m_Renderer->Clear(gapi::CLEAR_BUFFER_BIT::COLOR | gapi::CLEAR_BUFFER_BIT::DEPTH);

    m_Window->SetViewport({0, 0, (int)fm.image.r_Width, (int)fm.image.r_Height} , 1);
}

u0 SceneRenderer::EndBake() {
    _FlushBatch();

    auto pair = m_FrameBakers.top();
    pair.first->EndBake();

    m_Window->SetViewport(pair.second);

    m_FrameBakers.pop();
}
