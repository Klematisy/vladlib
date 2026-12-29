#include "../graphics_api.h"
#include "graphics_api_opengl.h"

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

#include "logger.h"

u0 addElementBuffer(VertexArrayGL& va, const ElementBufferGL& eb) {
    GlCall(glBindVertexArray(va.id));
    GlCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eb.id));

    GlCall(glBindVertexArray(0));
    GlCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
}

u0 addVertexBuffer(VertexArrayGL& va, const VertexArrayLayoutGL& layout, const VertexBufferGL& vb) {
    GlCall(glBindVertexArray(va.id));
    GlCall(glBindBuffer(GL_ARRAY_BUFFER, vb.id));

    u32 i = 0;
    for (const LayoutData &element : layout.r_Layouts) {
        GlCall(glVertexAttribPointer(i, (i32) element.size, GL::ConvertAPITypeToGlType(element.type), GL_FALSE,  layout.r_Offset, (u0*) element.offset));
        GlCall(glEnableVertexAttribArray(i++));
    }

    GlCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
    GlCall(glBindVertexArray(0));
}



FramebufferGL::FramebufferGL() {
    GlCall(glGenFramebuffers(1, &m_FBO));
}

FramebufferGL::~FramebufferGL() {
    GlCall(glDeleteFramebuffers(1, &m_FBO));
}

u0 FramebufferGL::Bind() const {
    GlCall(glBindFramebuffer(GL_FRAMEBUFFER, m_FBO));
}

u0 FramebufferGL::UnBind() const {
    GlCall(glBindFramebuffer(GL_FRAMEBUFFER, 0));
}

RenderbufferGL::RenderbufferGL() {
    GlCall(glGenRenderbuffers(1, &m_RB));
}

RenderbufferGL::~RenderbufferGL() {
    GlCall(glDeleteRenderbuffers(1, &m_RB));
}

u0 RenderbufferGL::Init(u32 width, u32 height, gapi::INTERNAL_FORMAT depthStencil) {
    GlCall(glBindRenderbuffer(GL_RENDERBUFFER, m_RB));

    r_Width = width;
    r_Height = height;
    GlCall(glRenderbufferStorage(GL_RENDERBUFFER, GL::INTERNAL_FORMAT[TO_INT(depthStencil)], r_Width, r_Height));

    GlCall(glBindRenderbuffer(GL_RENDERBUFFER, 0));
}

u0 RenderbufferGL::Bind() const {
    GlCall(glBindRenderbuffer(GL_RENDERBUFFER, m_RB));
}

u0 RenderbufferGL::UnBind() const {
    GlCall(glBindRenderbuffer(GL_RENDERBUFFER, 0));
}


u0 gapi::AttachFramebufferToRenderbuffer(const Framebuffer& fb, const Renderbuffer& rb, INTERNAL_FORMAT depthStencil) {
    fb.Bind();
    rb.Bind();

    GlCall(glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL::INTERNAL_FORMAT[TO_INT(depthStencil)], GL_RENDERBUFFER, rb.m_RB));

    rb.UnBind();
    fb.UnBind();
}

u0 gapi::AttachTextureToFramebuffer(const Framebuffer& fb, const Texture2D& tex, INTERNAL_FORMAT attachment) {
    fb.Bind();
    tex.Bind(0);

    GlCall(glFramebufferTexture(GL_FRAMEBUFFER, GL::INTERNAL_FORMAT[TO_INT(attachment)], tex.m_ID, 0));

    tex.UnBind();
    fb.UnBind();
}

u0 gapi::AttachTextureArrayToFramebuffer(const Framebuffer& fb, const TextureArray& tex, INTERNAL_FORMAT attachment, u32 layer) {
    fb.Bind();
    tex.Bind();

    GlCall(glFramebufferTextureLayer(GL_FRAMEBUFFER, GL::INTERNAL_FORMAT[TO_INT(attachment)], tex.m_ID, 0, layer));

    tex.UnBind();
    fb.UnBind();
}
