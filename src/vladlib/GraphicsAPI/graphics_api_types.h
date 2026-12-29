#pragma once

#include <memory>
#include <vector>

#include "common.h"

namespace gapi {
    enum class API_TYPE { INT, FLOAT, UINT, UCHAR, BOOL };
    enum class API_BOOLEAN : bool { FALSE = false, TRUE = true };

    enum class BUFFER_TYPE { ARRAY, ELEMENT_ARRAY, FRAME, RENDER };
    enum class DRAW_TYPE { STATIC, DYNAMIC };
    enum class RENDERER_TYPE { TRIANGLES, LINES, POINTS };

    enum class SHADER_TYPE : u32 { VERTEX = 1 << 0, FRAGMENT = 1 << 1, COMPUTE = 1 << 2, GEOMETRY = 1 << 3 };
    enum class SHADER_COMPILE { STATUS, INFO_LOG_LENGTH };
    enum class SHADER_PROGRAM_COMPILE { LINK_STATUS, INFO_LOG_LENGTH };

    enum class TEXTURE_TYPE { _2D, _3D, ARRAY };
    enum class FORMAT { RED, GREEN, BLUE, ALPHA, RGB, RGBA };
    enum class INTERNAL_FORMAT { RGB8, RGBA8, DEPTH24_STENCIL8, DEPTH_STENCIL_ATTACHMENT, COLOR_ATTACHMENT0 };
    enum class TEXTURE_PROPERTY { MIN_FILTER, MAG_FILTER, WRAP_S, WRAP_T };
    enum class TEXTURE_PARAM { NEAREST, LINEAR, CLAMP_TO_EDGE };

    enum class CLEAR_BUFFER_BIT : u32 { COLOR = 1 << 0, DEPTH = 1 << 1, STENCIL = 1 << 2 };
    enum class BLEND_PARAM { SRC_ALPHA, ONE_MINUS_SRC_ALPHA };

    inline bool hasType(CLEAR_BUFFER_BIT prop, CLEAR_BUFFER_BIT set) {
        return (static_cast<u32>(prop) & static_cast<u32>(set)) != 0;
    }

    inline bool hasType(SHADER_TYPE prop, SHADER_TYPE set) {
        return (static_cast<u32>(prop) & static_cast<u32>(set)) != 0;
    }

    inline constexpr CLEAR_BUFFER_BIT operator|(CLEAR_BUFFER_BIT a, CLEAR_BUFFER_BIT b) {
        return static_cast<CLEAR_BUFFER_BIT>(
            static_cast<u32>(a) |
            static_cast<u32>(b)
        );
    }

    inline constexpr SHADER_TYPE operator|(SHADER_TYPE a, SHADER_TYPE b) {
        return static_cast<SHADER_TYPE>(
            static_cast<u32>(a) |
            static_cast<u32>(b)
        );
    }

    inline constexpr u32 operator&(SHADER_TYPE a, SHADER_TYPE b) {
        return static_cast<u32>(a) & static_cast<u32>(b);
    }

    using GraphicsObject = u32;

    struct TextureParameters;
    class ImageInfo;
    class TextureArray;
    class ITexture;
    class Texture2D;
    class Renderbuffer;
    class Framebuffer;
    class RendererInstance;
    class Shader;
    class ShaderCompiler;
    class ShaderProgram;

    template<class T>
    using smart_ptr = std::unique_ptr<T>;

    using FramebufferPTR    = smart_ptr<Framebuffer>;
    using RenderbufferPTR   = smart_ptr<Renderbuffer>;
    using Texture2DPTR      = smart_ptr<Texture2D>;
    using TextureArrayPTR   = smart_ptr<TextureArray>;
    using ShaderPTR         = smart_ptr<Shader>;
    using ShaderCompilerPTR = smart_ptr<ShaderCompiler>;
    using ShaderProgramPTR  = smart_ptr<ShaderProgram>;
    using RendererPTR       = smart_ptr<RendererInstance>;

    u0 initGraphicsBackend();
    std::string getShaderLanguageVersion();
    u0 initGraphicsContext(u32 majorV, u32 minorV);
    std::string parseFile(const std::string& filePath);
    std::string getShaderTypeInStr(gapi::SHADER_TYPE type);
    void blendFunc(gapi::BLEND_PARAM param1, gapi::BLEND_PARAM param2);
    std::string getApiVersion();
    i32 getMaxArrayTexLayers();
    i32 enableDepthTest();
    i32 enableBlending();

    u0 AttachFramebufferToRenderbuffer(const Framebuffer& fb, const Renderbuffer& rb, INTERNAL_FORMAT depthStencil);
    u0 AttachTextureToFramebuffer(const Framebuffer& fb, const Texture2D& tex, INTERNAL_FORMAT attachment);
    u0 AttachTextureArrayToFramebuffer(const Framebuffer& fb, const TextureArray& tex, INTERNAL_FORMAT attachment, u32 layer);

    struct TextureParameters {
        bool operator==(const TextureParameters& other) const {
            return wrapT == other.wrapT &&
                   wrapS == other.wrapS &&
                   magFilter == other.magFilter &&
                   minFilter == other.minFilter;
        }

        gapi::TEXTURE_PARAM magFilter = gapi::TEXTURE_PARAM::NEAREST;
        gapi::TEXTURE_PARAM minFilter = gapi::TEXTURE_PARAM::NEAREST;
        gapi::TEXTURE_PARAM wrapS = gapi::TEXTURE_PARAM::CLAMP_TO_EDGE;
        gapi::TEXTURE_PARAM wrapT = gapi::TEXTURE_PARAM::CLAMP_TO_EDGE;
    };

    FramebufferPTR createFramebuffer();
    RenderbufferPTR createRenderbuffer();
    Texture2DPTR createTexture();
    TextureArrayPTR createTexutreArray(u32 width, u32 height, u32 layersCount, const TextureParameters& tp = {});
    ShaderPTR createShader(std::string filePath, gapi::SHADER_TYPE shaderType);
    ShaderCompilerPTR createShaderCompiler();
    ShaderProgramPTR createShaderProgram();
    RendererPTR createRenderer();

    struct Point2 {
        union { f32 x, r; };
        union { f32 y, g; };
    };

    struct Point3 {
        union { f32 x, r; };
        union { f32 y, g; };
        union { f32 z, b; };
    };

    struct Point4 {
        union { f32 x, r; };
        union { f32 y, g; };
        union { f32 z, b; };
        union { f32 m, a; };
    };

    struct Vertex {
        Point3 pos {0};
        Point4 col {0};
        Point3 uv  {0};
    };

    struct RenderItem {
        // TODO: replace it on stack
        std::vector<Vertex> vertices;
        std::vector<u32> indices;
        u32 maxIndex = 0;

        const ShaderProgram* shader = nullptr;
        const ITexture* texture = nullptr;
        gapi::RENDERER_TYPE renderType = gapi::RENDERER_TYPE::TRIANGLES;
    };
}
