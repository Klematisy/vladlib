#include <memory>

#include "GraphicsAPI/graphics_api.h"
#include "type_casting.h"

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

void gapi::blendFunc(gapi::BLEND_PARAM param1, gapi::BLEND_PARAM param2) {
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
