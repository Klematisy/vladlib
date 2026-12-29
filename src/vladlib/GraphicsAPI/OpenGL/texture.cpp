#include "graphics_api_opengl.h"
#include "logger.h"
#include "../graphics_api.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "GL/glew.h"
#define TO_INT(X) static_cast<int>(X)

struct GL {
    static constexpr int BUFFER_TYPE[] = { GL_ARRAY_BUFFER, GL_ELEMENT_ARRAY_BUFFER, GL_FRAMEBUFFER, GL_RENDERBUFFER };
    static constexpr int DRAW_TYPE[] = { GL_STATIC_DRAW, GL_DYNAMIC_DRAW };

    static constexpr int RENDERER_TYPE[] = { GL_TRIANGLES, GL_LINES, GL_POINTS };
    static constexpr int CLEAR_BUFFER_BIT[] = { GL_COLOR_BUFFER_BIT, GL_DEPTH_BUFFER_BIT, GL_STENCIL_BUFFER_BIT };

    static constexpr int SHADER_TYPE[] = { GL_VERTEX_SHADER, GL_FRAGMENT_SHADER, GL_COMPUTE_SHADER, GL_GEOMETRY_SHADER };
    static constexpr int SHADER_COMPILE[] = { GL_COMPILE_STATUS, GL_INFO_LOG_LENGTH };
    static constexpr int SHADER_PROGRAM_COMPILE[] = { GL_LINK_STATUS, GL_INFO_LOG_LENGTH };

    static constexpr int TEXTURE_TYPE[] = { GL_TEXTURE_2D, GL_TEXTURE_3D, GL_TEXTURE_2D_ARRAY };
    static constexpr int FORMAT[] = { GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA, GL_RGB, GL_RGBA };
    static constexpr int INTERNAL_FORMAT[] = { GL_RGB8, GL_RGBA8, GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL_ATTACHMENT, GL_COLOR_ATTACHMENT0 };
    static constexpr int TEXTURE_PROPERTY[] = { GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER, GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T };
    static constexpr int TEXTURE_PARAM[] = { GL_NEAREST, GL_LINEAR, GL_CLAMP_TO_EDGE };

    static constexpr int BLEND_PARAM[] = { GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA };

    static GLenum ConvertAPITypeToGlType(gapi::API_TYPE type);
};

u0 ImageInfo::Init(u32 w, u32 h, u32 bpp, Range&& bitmap) {
    r_Width = w;
    r_Height = h;
    r_BPP = bpp;
    r_Bitmap = std::move(bitmap);
}

u0 ImageInfo::Init(const char* fileName) {
    r_Bitmap.data = stbi_load(fileName, (i32*)&r_Width, (i32*)&r_Height, (i32*)&r_BPP, 4);
    if (!r_Bitmap.data) {
        using namespace std::string_literals;
        LOGERR("STBi: Image '"s + fileName + "' hasn't loaded!");
    }
}

static const i32 stbi_init = []() {
    stbi_set_flip_vertically_on_load(1);
    return 0;
}();

Texture2DGL::Texture2DGL()
    : Texture2D()
{
    glGenTextures(1, &m_ID);
}

Texture2DGL::Texture2DGL(Texture2DGL&& other)
    : Texture2D()
{
    m_ID = other.m_ID;
    other.m_ID = 0;
}

Texture2DGL::~Texture2DGL() {
    glDeleteTextures(1, &m_ID);
}

Texture2DGL& Texture2DGL::operator=(Texture2DGL&& other) {
    m_ID = other.m_ID;
    other.m_ID = 0;

    return *this;
}

void Texture2DGL::Bind(u32 slot) const {
    glActiveTexture(slot);
    glBindTexture(GL_TEXTURE_2D, m_ID);
}

void Texture2DGL::UnBind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture2DGL::Upload(const ImageInfo &info) {
    Bind();

    auto& tp = r_TexParameters;
    if (tp != info.texParams) {
        tp = info.texParams;

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL::TEXTURE_PARAM[TO_INT(tp.magFilter)]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL::TEXTURE_PARAM[TO_INT(tp.minFilter)]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL::TEXTURE_PARAM[TO_INT(tp.wrapS)]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL::TEXTURE_PARAM[TO_INT(tp.wrapT)]);
    }

    if (m_AllocatedW != info.r_Width || m_AllocatedH != info.r_Height) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL::INTERNAL_FORMAT[TO_INT(INTERNAL_FORMAT::RGBA8)], info.r_Width, info.r_Height, 0, GL::FORMAT[TO_INT(FORMAT::RGBA)], GL::ConvertAPITypeToGlType(API_TYPE::UCHAR), info.r_Bitmap.data);
        m_AllocatedW = info.r_Width;
        m_AllocatedH = info.r_Height;
    } else
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, info.r_Width, info.r_Height, GL::FORMAT[TO_INT(FORMAT::RGBA)], GL::ConvertAPITypeToGlType(API_TYPE::UCHAR), info.r_Bitmap.data);

    r_Width = info.r_Width;
    r_Height = info.r_Height;

    UnBind();
}


TextureArrayGL::TextureArrayGL()
    : TextureArray()
{
    glGenTextures(1, &m_ID);
}

TextureArrayGL::TextureArrayGL(TextureArrayGL&& other) noexcept
    : TextureArray()
{
    r_Width = other.r_Width;
    r_Height = other.r_Height;
    r_Layers = other.r_Layers;
    m_ID = other.m_ID;

    other.r_Width = 0;
    other.r_Height = 0;
    other.r_Layers = 0;
    other.m_ID = 0;
}

TextureArrayGL& TextureArrayGL::operator=(TextureArrayGL&& other) {
    r_Width = other.r_Width;
    r_Height = other.r_Height;
    r_Layers = other.r_Layers;
    m_ID = other.m_ID;

    other.r_Width = 0;
    other.r_Height = 0;
    other.r_Layers = 0;
    other.m_ID = 0;

    return *this;
}

TextureArrayGL::~TextureArrayGL() {
    glDeleteTextures(1, &m_ID);
}

void TextureArrayGL::Init(u32 width, u32 height, u32 layers, const TextureParameters& tp) {
    Bind();

    r_Width = width;
    r_Height = height;
    r_Layers = layers;
    r_TexParameters = tp;

    i32 maxLayers = 0;
    glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &maxLayers);
    if (layers > maxLayers) {
        r_Layers = maxLayers;
        LOGWARN("TEXTURE ARRAY: You specified layers count more than your PC support. "
                       "That's why layer count will be equal max layer count on your PC");
        return;
    }

    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL::TEXTURE_PARAM[TO_INT(tp.magFilter)]);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL::TEXTURE_PARAM[TO_INT(tp.minFilter)]);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL::TEXTURE_PARAM[TO_INT(tp.wrapS)]);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL::TEXTURE_PARAM[TO_INT(tp.wrapT)]);

    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL::INTERNAL_FORMAT[TO_INT(INTERNAL_FORMAT::RGBA8)],
                    (i32) r_Width, (i32) r_Height, (i32) r_Layers,
                    0, GL::FORMAT[TO_INT(FORMAT::RGBA)], GL::ConvertAPITypeToGlType(API_TYPE::UCHAR), nullptr);
    UnBind();
}

void TextureArrayGL::AddImage(const ImageInfo& info, u32 xOffset, u32 yOffset, u32 slot)
{
    if (slot >= r_Layers) {
        LOGERR("TEXTURE ARRAY OPENGL: Slot index out of range!");
        return;
    }

    if (r_Width < info.r_Width || r_Height < info.r_Height) {
        LOGERR("TEXTURE ARRAY OPENGL: Texture out of texture array range!");
        return;
    }

    glBindTexture(GL_TEXTURE_2D_ARRAY, m_ID);
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0,
                    (i32) xOffset, (i32) yOffset, (i32) slot,
                    (i32) info.r_Width, (i32) info.r_Height, 1,
                    GL::FORMAT[TO_INT(FORMAT::RGBA)], GL::ConvertAPITypeToGlType(API_TYPE::UCHAR), info.r_Bitmap.data);
}

void TextureArrayGL::Bind(u32 slot) const {
    if (m_ID == 0) {
        LOGERR("TextureArrayGL is empty!");
        return;
    }
    glActiveTexture(slot);
    glBindTexture(GL_TEXTURE_2D_ARRAY, m_ID);
}

void TextureArrayGL::UnBind() const {
    glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
}
