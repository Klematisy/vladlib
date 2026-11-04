#include "GraphicsAPI/graphics_api.h"
#include "graphics_api_opengl.h"

#include "type_casting.h"
#include "logger.h"

using namespace std::string_literals;

static void GLClearError() {
    while (glGetError() != GL_NO_ERROR);
}

static bool GLLogError(std::string func, u32 line) {
    while (GLenum error = glGetError()) {
        LOGERR("GLERR: "s + func + ":" + TO_STR(line) + ": " + TO_STR(i32(error)));
        return false;
    }
    return true;
}

#define GlCall(x) GLClearError(); \
                  x;              \
                  GLLogError(__func__, __LINE__);

// static void GLLogAllErrors() {
//     while (1) {
//         GLenum error = glGetError();
//         if (error == GL_NO_ERROR) break;
//         LOGERR("OpenGL Error "s + TO_STR(i32(error)));
//     }
// }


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
        GlCall(glVertexAttribPointer(i, (int) element.size, GL::ConvertAPITypeToGlType(element.type), GL_FALSE,  layout.r_Offset, (u0*) element.offset));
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
