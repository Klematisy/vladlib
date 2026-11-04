#pragma once

#include <vector>
#include <unordered_map>

#include "glm/glm.hpp"

#include "GraphicsAPI/graphics_api_types.h"
#include "common.h"

namespace gapi {
    class ContextAPIInfo {
        friend u0 initGraphicsContext(u32 majorV, u32 minorV);
        friend u0 initGraphicsBackend();
    PUBLIC
        inline static ContextAPIInfo& Get() {
            static ContextAPIInfo instance;
            return instance;
        }

#define CONTEXT_ISNT_INITED -1
        inline bool IsContextInited() { return r_MajorV != CONTEXT_ISNT_INITED && r_MinorV != CONTEXT_ISNT_INITED; }
        inline bool IsAPIInited() { return !r_APIName.empty(); }
    READONLY
        i32 r_MajorV = CONTEXT_ISNT_INITED;
        i32 r_MinorV = CONTEXT_ISNT_INITED;
        std::string r_APIName;

    PRIVATE
        ContextAPIInfo() = default;
#undef CONTEXT_ISNT_INITED
    };

    class ImageInfo {
    PUBLIC
        ImageInfo() = default;
        u0 Init(u32 w, u32 h, u32 bpp, Range&& bitmap = {});
        u0 Init(const char* fileName);

        TextureParameters texParams;
    READONLY
        u32 r_Width = 0;
        u32 r_Height = 0;
        u32 r_BPP = 0;
        Range r_Bitmap;
    };

    class ITexture {
    PUBLIC
        virtual u0 Bind(u32 slot = 0) const = 0;
        virtual u0 UnBind() const = 0;

    READONLY
        u32 r_Width = 0;
        u32 r_Height = 0;

        TextureParameters r_TexParameters;
    PROTECTED
        u32 m_ID = 0;
    };

    class Texture2D : public ITexture {
    PUBLIC
        Texture2D() = default;
        virtual ~Texture2D() = default;

        virtual u0 Upload(const ImageInfo& info) = 0;

        friend u0 AttachTextureToFramebuffer(const Framebuffer& fb,const Texture2D& tex, gapi::INTERNAL_FORMAT attachment);
        friend u0 AttachTextureArrayToFramebuffer(const Framebuffer& fb, const TextureArray& tex, gapi::INTERNAL_FORMAT attachment, u32 layer);
    PROTECTED
        u32 m_AllocatedW = 0;
        u32 m_AllocatedH = 0;
    };

    class TextureArray : public ITexture {
    PUBLIC
        TextureArray() = default;
        virtual ~TextureArray() = default;

        virtual u0 AddImage(const ImageInfo& info, u32 xOffset, u32 yOffset, u32 slot) = 0;
        virtual u0 Init(u32 width, u32 height, u32 layersCount, const TextureParameters& tp = {}) = 0;

        friend u0 AttachTextureArrayToFramebuffer(const Framebuffer& fb, const TextureArray& tex, gapi::INTERNAL_FORMAT attachment, u32 layer);
    READONLY
        u32 r_Layers = 0;
    };

    class Framebuffer {
    PUBLIC
        Framebuffer() = default;
        virtual ~Framebuffer() = default;

        virtual u0 Bind() const = 0;
        virtual u0 UnBind() const = 0;

        friend u0 AttachTextureToFramebuffer(const Framebuffer& fb, const Texture2D& tex, gapi::INTERNAL_FORMAT attachment);
        friend u0 AttachTextureArrayToFramebuffer(const Framebuffer& fb, const TextureArray& tex, gapi::INTERNAL_FORMAT attachment, u32 layer);
        friend u0 AttachFramebufferToRenderbuffer(const Framebuffer& fb, const Renderbuffer& rb, gapi::INTERNAL_FORMAT depthStencil);
    PROTECTED
        u32 m_FBO = 0;
    };

    class Renderbuffer {
    PUBLIC
        Renderbuffer() = default;
        virtual ~Renderbuffer() = default;

        virtual u0 Init(u32 width, u32 height, gapi::INTERNAL_FORMAT depthStencil) = 0;

        virtual u0 Bind() const = 0;
        virtual u0 UnBind() const = 0;

        friend u0 AttachFramebufferToRenderbuffer(const Framebuffer& fb, const Renderbuffer& rb, gapi::INTERNAL_FORMAT depthStencil);
    READONLY
        u32 r_Width = 0;
        u32 r_Height = 0;
    PROTECTED
        u32 m_RB = 0;
    };

    class Shader {
        friend class ShaderCompiler;
        friend class ShaderProgram;
    PUBLIC
        Shader() = default;
        virtual ~Shader() = default;

    PROTECTED
        std::string m_FilePath;
        gapi::SHADER_TYPE m_ShaderType;
        u32 m_Id = 0;
    };

    // TODO: ваще нахуй убрать этот класс надо
    class ShaderCompiler {
    PUBLIC
        virtual ~ShaderCompiler() = default;

        std::vector<std::string> precompiledOptions;
        bool printPreprocessedFiles = false;

        virtual u0 Compile(Shader* shader) = 0;
    PROTECTED
        virtual i32 CheckShaderErrors(Shader* shader) = 0;
    };

    class ShaderProgram {
    PUBLIC
        ShaderProgram() = default;
        virtual ~ShaderProgram() = default;

        virtual u0 Bind() const = 0;
        virtual u0 UnBind() const = 0;

        virtual u0 AttachShader(const Shader* shader) = 0;
        virtual u0 LinkProgram() = 0;
        virtual u0 ClearShaders() = 0;

        //-----------------------------UNIFORMS-----------------------------//
        virtual u0 SetInt(const std::string& name, int value) const = 0;
        virtual u0 SetFloat(const std::string& name, f32 value) const = 0;
        virtual u0 SetFloat2(const std::string& name, const glm::vec2& val) const = 0;
        virtual u0 SetIntArray(const std::string& name, u32 count, const int* value) const = 0;
        virtual u0 SetMatrixFloat4(const std::string& name, const f32* value_ptr) const = 0;
        //-----------------------------UNIFORMS-----------------------------//

    PROTECTED
        virtual i32 GetUniformLocation(const std::string& name) const = 0;
        virtual i32 CheckLinkingErrors() const = 0;
    PROTECTED
        std::vector<const Shader*> m_AttachedShaders;
        mutable std::unordered_map<std::string, int> m_UniformLocations;
        GraphicsObject m_ShaderProgram = 0;
    };

    struct RenderStats {
        u32 drawCalls = 0;
        u32 triangles = 0;
        u32 textureBinds = 0;
    };

    class RendererInstance {
    PUBLIC
        RendererInstance() = default;
        virtual ~RendererInstance() = default;

        virtual u0 Draw(const RenderItem& e) = 0;
        virtual u0 Clear(CLEAR_BUFFER_BIT bits) = 0;
    READONLY
        mutable RenderStats r_Stats;
    };
}
