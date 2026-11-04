#include "graphics_api_opengl.h"
#include "type_casting.h"
#include "logger.h"

static void GLClearError() {
    while (glGetError() != GL_NO_ERROR);
}

static bool GLLogError() {
    while (GLenum error = glGetError()) {
        LOGERR("OpenGL Error" + TO_STR(error));
        return false;
    }
    return true;
}

#define GlCall(x) GLClearError(); \
                  x;              \
                  GLLogError();

static void GLLogAllErrors() {
    while (1) {
        GLenum error = glGetError();
        if (error == GL_NO_ERROR) break;
        LOGERR("OpenGL Error" + TO_STR(error));
    }
}

RendererGL::RendererGL() {
    GlCall(glGenBuffers(1, &m_vb.id));
    GlCall(glGenBuffers(1, &m_eb.id));
    GlCall(glGenVertexArrays(1, &m_va.id));

    GlCall(glBindBuffer(GL_ARRAY_BUFFER, m_vb.id));
    GlCall(glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW));

    GlCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_eb.id));
    GlCall(glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW));

    GlCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
    GlCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));

    VertexArrayLayoutGL layout;
    layout.Add<float>(3);
    layout.Add<float>(4);
    layout.Add<float>(3);

    addVertexBuffer(m_va, layout, m_vb);
    addElementBuffer(m_va, m_eb);
}

RendererGL::~RendererGL() {
    GlCall(glDeleteBuffers(1, &m_vb.id));
    GlCall(glDeleteBuffers(1, &m_eb.id));
    GlCall(glDeleteVertexArrays(1, &m_va.id));
}

u0 RendererGL::Draw(const RenderItem& item) {
    GlCall(glBindBuffer(GL_ARRAY_BUFFER, m_vb.id));
    if (m_vb.capacity < item.vertices.size() * sizeof(Vertex)) {
        m_vb.capacity = item.vertices.size() * sizeof(Vertex);
        GlCall(glBufferData(GL_ARRAY_BUFFER, m_vb.capacity, item.vertices.data(), GL_DYNAMIC_DRAW));
    } else {
        GlCall(glBufferSubData(GL_ARRAY_BUFFER, 0, item.vertices.size() * sizeof(Vertex), item.vertices.data()));
    }
    GlCall(glBindBuffer(GL_ARRAY_BUFFER, 0));


    GlCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_eb.id));
    m_eb.count = item.indices.size();
    if (m_eb.capacity < item.indices.size() * sizeof(u32)) {
        m_eb.capacity = item.indices.size() * sizeof(u32);
        GlCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_eb.capacity, item.indices.data(), GL_DYNAMIC_DRAW));
    } else {
        GlCall(glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, item.indices.size() * sizeof(u32), item.indices.data()));
    }
    GlCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));

    GlCall(glBindVertexArray(m_va.id));
    item.shader->Bind();
    item.texture->Bind();

    GlCall(glDrawElements(GL::RENDERER_TYPE[TO_INT(item.renderType)], static_cast<i32>(m_eb.count), GL_UNSIGNED_INT, nullptr));

    GlCall(glBindVertexArray(0));
    item.shader->UnBind();
    item.texture->UnBind();

    r_Stats.drawCalls++;
    r_Stats.triangles += m_eb.count;
}

u0 RendererGL::Clear(CLEAR_BUFFER_BIT bits) {
    GLbitfield result = 0;

    if ((static_cast<i32>(bits) & static_cast<u32>(CLEAR_BUFFER_BIT::COLOR)) != 0) {
        result |= GL_COLOR_BUFFER_BIT;
    }
    if ((static_cast<i32>(bits) & static_cast<u32>(CLEAR_BUFFER_BIT::DEPTH)) != 0) {
        result |= GL_DEPTH_BUFFER_BIT;
    }
    if ((static_cast<i32>(bits) & static_cast<u32>(CLEAR_BUFFER_BIT::STENCIL)) != 0) {
        result |= GL_STENCIL_BUFFER_BIT;
    }

    glClear(result);
}

//u0 Renderer::DrawEdges(bool de) {
//    m_DrawEdges = {};
//    m_DrawEdges = de;
//}

//u0 Renderer::DrawLines(const ShaderProgram &shader, const VertexArray &va, const ElementBuffer &eb) {
//    va.Bind();
//    eb.Bind();
//    shader.Bind();
//
//    // TODO: RAW OPENGL
//    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
//    gapi->DrawElements(RENDERER_TYPE::TRIANGLES, static_cast<int>(eb.GetCount()), API_TYPE::UINT, nullptr);
//    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
//}
