#include <memory>

#include "../graphics_api.h"

#include "GL/glew.h"
#define TO_INT(X) static_cast<int>(X)

struct GL {
    static constexpr i32 BUFFER_TYPE[] = { GL_ARRAY_BUFFER, GL_ELEMENT_ARRAY_BUFFER, GL_FRAMEBUFFER, GL_RENDERBUFFER };
    static constexpr i32 DRAW_TYPE[] = { GL_STATIC_DRAW, GL_DYNAMIC_DRAW };

    static constexpr i32 RENDERER_TYPE[] = { GL_TRIANGLES, GL_LINES, GL_POINTS };
    static constexpr i32 CLEAR_BUFFER_BIT[] = { GL_COLOR_BUFFER_BIT, GL_DEPTH_BUFFER_BIT, GL_STENCIL_BUFFER_BIT };

    static constexpr i32 SHADER_TYPE[] = { GL_VERTEX_SHADER, GL_FRAGMENT_SHADER, GL_COMPUTE_SHADER, GL_GEOMETRY_SHADER };
    static constexpr i32 SHADER_COMPILE[] = { GL_COMPILE_STATUS, GL_INFO_LOG_LENGTH };
    static constexpr i32 SHADER_PROGRAM_COMPILE[] = { GL_LINK_STATUS, GL_INFO_LOG_LENGTH };

    static constexpr i32 TEXTURE_TYPE[] = { GL_TEXTURE_2D, GL_TEXTURE_3D, GL_TEXTURE_2D_ARRAY };
    static constexpr i32 FORMAT[] = { GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA, GL_RGB, GL_RGBA };
    static constexpr i32 INTERNAL_FORMAT[] = { GL_RGB8, GL_RGBA8, GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL_ATTACHMENT, GL_COLOR_ATTACHMENT0 };
    static constexpr i32 TEXTURE_PROPERTY[] = { GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER, GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T };
    static constexpr i32 TEXTURE_PARAM[] = { GL_NEAREST, GL_LINEAR, GL_CLAMP_TO_EDGE };

    static constexpr i32 BLEND_PARAM[] = { GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA };

    static GLenum ConvertAPITypeToGlType(gapi::API_TYPE type);
};

#include "graphics_api_opengl.h"
#include "glfw_window.h"

#define createPTR std::make_unique

GLenum GL::ConvertAPITypeToGlType(API_TYPE type) {
    switch (type) {
        case API_TYPE::FLOAT: return GL_FLOAT;
        case API_TYPE::INT:   return GL_INT;
        case API_TYPE::UINT:  return GL_UNSIGNED_INT;
        case API_TYPE::UCHAR: return GL_UNSIGNED_BYTE;
        case API_TYPE::BOOL:  return GL_BOOL;
    }

    return 0;
}

std::string gapi::getShaderLanguageVersion() {
    std::string result = "#version ";
    auto& context = ContextAPIInfo::Get();
    result += std::to_string(context.r_MajorV);
    result += std::to_string(context.r_MinorV);
    result += "0 core\n"; // TODO: обдумать

    return result;
}

u0 gapi::initGraphicsBackend() {
    auto& context = ContextAPIInfo::Get();
    context.r_APIName = "GLEW OpenGL";
}

std::string gapi::getApiVersion() {
    return (const char*)glGetString(GL_VERSION);
}

i32 gapi::enableDepthTest() {
    glEnable(GL_DEPTH_TEST);
    return 0;
}

u0 gapi::blendFunc(gapi::BLEND_PARAM param1, gapi::BLEND_PARAM param2) {
    glBlendFunc(GL::BLEND_PARAM[TO_INT(param1)], GL::BLEND_PARAM[TO_INT(param2)]);
}

i32 gapi::getMaxArrayTexLayers() {
    i32 layerCount;
    glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &layerCount);
    return (i32) layerCount;
}

i32 gapi::enableBlending() {
    glEnable(GL_BLEND);
    return 0;
}

#ifdef __VLADLIB_GLFW__
WindowPTR gapi::createWindow(u32 w, u32 h, const char* name) {
    return createPTR<WindowGLFW>(w, h, name);
}
#endif

FramebufferPTR gapi::createFramebuffer() {
    return createPTR<FramebufferGL>();
}

RenderbufferPTR gapi::createRenderbuffer() {
    return createPTR<RenderbufferGL>();
}

Texture2DPTR gapi::createTexture() {
    return createPTR<Texture2DGL>();
}

TextureArrayPTR gapi::createTexutreArray(u32 width, u32 height, u32 layersCount, const TextureParameters& tp) {
    auto texArr = createPTR<TextureArrayGL>();
    texArr->Init(width, height, layersCount, tp);

    return texArr;
}

ShaderPTR gapi::createShader(std::string filePath, gapi::SHADER_TYPE shaderType) {
    return createPTR<ShaderGL>(filePath, shaderType);
}

ShaderCompilerPTR gapi::createShaderCompiler() {
    return createPTR<ShaderCompilerGL>();
}

ShaderProgramPTR gapi::createShaderProgram() {
    return createPTR<ShaderProgramGL>();
}

RendererPTR gapi::createRenderer() {
    return createPTR<RendererGL>();
}
