#pragma once

#include "../graphics_api.h"
#include "GraphicsAPI/OpenGL/preprocessor.h"
#include "GraphicsAPI/common.h"
#include "GraphicsAPI/graphics_api_types.h"

using namespace gapi;

class VertexBufferGL {
PUBLIC
    gapi::DRAW_TYPE drawType;
    u32 capacity = 0;
    u32 id = 0;
};

class ElementBufferGL {
PUBLIC
    u32 count = 0;
    u32 capacity = 0;
    DRAW_TYPE drawType;
    u32 id = 0;
};

struct LayoutData {
    u32 size = 0;
    u32 offset = 0;
    gapi::API_TYPE type = gapi::API_TYPE::INT;
};

class VertexArrayLayoutGL {
PUBLIC
    template<class T>
    u0 Add(u32 i) {
        r_Layouts.push_back({i, r_Offset});
        r_Offset += i * sizeof(T);
    }

    template<>
    u0 Add<f32>(u32 i) {
        r_Layouts.push_back({i, r_Offset, gapi::API_TYPE::FLOAT});
        r_Offset += i * sizeof(f32);
    }

    template<>
    u0 Add<unsigned int>(u32 i) {
        r_Layouts.push_back({i, r_Offset, gapi::API_TYPE::UINT});
        r_Offset += i * sizeof(unsigned int);
    }

    template<>
    u0 Add<unsigned char>(u32 i) {
        r_Layouts.push_back({i, r_Offset, gapi::API_TYPE::UCHAR});
        r_Offset += i;
    }


READONLY
    u32 r_Offset = 0;
    std::vector<LayoutData> r_Layouts;
};

class VertexArrayGL {
PUBLIC
    VertexArrayGL& operator=(VertexArrayGL&& other);
    u32 id = 0;
};

u0 addElementBuffer(VertexArrayGL& va, const ElementBufferGL& vb);
u0 addVertexBuffer(VertexArrayGL& va, const VertexArrayLayoutGL& layout, const VertexBufferGL& vb);

class RenderbufferGL : public Renderbuffer {
PUBLIC
    RenderbufferGL();
    ~RenderbufferGL();

    u0 Init(u32 width, u32 height, gapi::INTERNAL_FORMAT depthStencil) override;

    u0 Bind() const override;
    u0 UnBind() const override;
};

class FramebufferGL : public Framebuffer {
PUBLIC
    FramebufferGL();
    ~FramebufferGL();

    u0 Bind() const override;
    u0 UnBind() const override;
};

class Texture2DGL : public Texture2D {
PUBLIC
    Texture2DGL();
    ~Texture2DGL();

    Texture2DGL& operator=(Texture2DGL&& other);
    Texture2DGL(Texture2DGL&& other);

    u0 Upload(const ImageInfo& info) override;

    u0 Bind(u32 slot = 0) const override;
    u0 UnBind() const override;
};

class TextureArrayGL : public TextureArray {
PUBLIC
    TextureArrayGL();
    TextureArrayGL(TextureArrayGL&& other) noexcept;
    TextureArrayGL& operator=(TextureArrayGL&& other);
    ~TextureArrayGL();

    u0 Init(u32 width, u32 height, u32 layersCount, const TextureParameters& tp = {}) override;
    u0 AddImage(const ImageInfo& info, u32 xOffset, u32 yOffset, u32 slot) override;

    u0 Bind(u32 slot = 0) const override;
    u0 UnBind() const override;
};


class ShaderGL : public Shader {
    friend class ShaderCompilerGL;
    friend class ShaderProgramGL;
PUBLIC
    ShaderGL(ShaderGL&& other) noexcept;
    ShaderGL& operator=(ShaderGL&& other) noexcept;

    ShaderGL(std::string filePath, gapi::SHADER_TYPE shaderType);
    ~ShaderGL();
};

class ShaderCompilerGL : public ShaderCompiler {
PUBLIC
    u0 Compile(Shader* shader) override;
PRIVATE
    void convertErrorLogToReadable(const std::vector<PreProcessor::FileField>& fields, i32 i);
    i32 CheckShaderErrors(Shader* shader) override;
    mutable std::string m_ErrorLog;
};

class ShaderProgramGL : public ShaderProgram {
PUBLIC
    ShaderProgramGL();
    ~ShaderProgramGL();

    ShaderProgramGL& operator=(const ShaderProgramGL& other);
    ShaderProgramGL& operator=(ShaderProgramGL&& other);

    u0 Bind() const override;
    u0 UnBind() const override;

    u0 AttachShader(const Shader* shader) override;
    u0 LinkProgram() override;
    u0 ClearShaders() override;

    //-----------------------------UNIFORMS-----------------------------//
    u0 SetInt(const std::string& name, int value) const override;
    u0 SetFloat(const std::string& name, float value) const override;
    u0 SetFloat2(const std::string& name, const glm::vec2& val) const override;
    u0 SetIntArray(const std::string& name, u32 count, const int* value) const override;
    u0 SetMatrixFloat4(const std::string& name, const float* value_ptr) const override;
    //-----------------------------UNIFORMS-----------------------------//

PRIVATE
    i32 GetUniformLocation(const std::string& name) const override;
    i32 CheckLinkingErrors() const override;
};

class RendererGL : public RendererInstance {
PUBLIC
    RendererGL();
    ~RendererGL();

    u0 Draw(const RenderItem& item) override;
    u0 Clear(CLEAR_BUFFER_BIT bits) override;

PRIVATE
    VertexBufferGL m_vb;
    ElementBufferGL m_eb;
    VertexArrayGL m_va;
};
