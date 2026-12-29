#include <filesystem>
#include <fstream>
#include <cassert>
#include <bit>

#include "../graphics_api_types.h"
#include "graphics_api_opengl.h"

#include "logger.h"
#include "preprocessor.h"

#include "../graphics_api.h"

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

std::string gapi::parseFile(const std::string& filePath) {
    std::ifstream file(filePath);
    using namespace std::string_literals;
    std::string ch;

    if (!file.is_open()) {
        LOGERR("PARSER: File '"s + filePath + "' isn't open!");
        assert(1);
    }

    std::string result;
    while (getline(file, ch)) {
        result.append(ch + '\n');
    }

    return result;
}

std::string gapi::getShaderTypeInStr(gapi::SHADER_TYPE type) {
    switch (type) {
        case gapi::SHADER_TYPE::VERTEX:   return "VERTEX";   break;
        case gapi::SHADER_TYPE::FRAGMENT: return "FRAGMENT"; break;
        case gapi::SHADER_TYPE::COMPUTE:  return "COMPUTE";  break;
        case gapi::SHADER_TYPE::GEOMETRY: return "GEOMETRY"; break;
    }
    return "";
}

ShaderGL::ShaderGL(std::string filePath, gapi::SHADER_TYPE shaderType)
    : Shader()
{
    glClearError();
    m_Id = glCreateShader(GL::SHADER_TYPE[std::countr_zero(u32(shaderType))]);
    GL_LOG_ERROR();
    m_FilePath = filePath;
    m_ShaderType = shaderType;
}

ShaderGL::ShaderGL(ShaderGL&& other) noexcept {
    m_ShaderType = other.m_ShaderType;
    m_FilePath = other.m_FilePath;
    m_Id = other.m_Id;

    other.m_FilePath = "";
    other.m_Id = 0;
}

ShaderGL& ShaderGL::operator=(ShaderGL&& other) noexcept {
    m_ShaderType = other.m_ShaderType;
    m_FilePath = other.m_FilePath;
    m_Id = other.m_Id;

    other.m_FilePath = "";
    other.m_Id = 0;
    return *this;
}

ShaderGL::~ShaderGL() {
    if (m_Id != 0) GlCall(glDeleteShader(m_Id));
}

u0 ShaderCompilerGL::convertErrorLogToReadable(const std::vector<PreProcessor::FileField>& fields, i32 i) {
    m_ErrorLog.erase(i, 7);

    std::string columnStr;
    std::string lineStr;
    bool isColumnReading = true;
    for (u32 j = i; j < m_ErrorLog.size(); j++) {
        if (m_ErrorLog[j] == ':') {
            if (!isColumnReading) {
                break;
            }
            isColumnReading = !isColumnReading;
            continue;
        }

        if (isColumnReading) {
            columnStr += m_ErrorLog[j];
        } else {
            lineStr += m_ErrorLog[j];
        }
    }

    u32 column = std::stoi(columnStr);
    u32 globalLine = std::stoi(lineStr);

    std::string errFileName;
    u32 localLine = 2;
    u32 localColumn = 0;

    const PreProcessor::FileField* fieldPtr = nullptr;
    for (const auto& field : fields) {
        localLine += field.linesCount;
        if (localLine >= globalLine) {
            fieldPtr = &field;
            errFileName = field.filePath;
            break;
        }
    }

    localLine = 0;
    for (const auto& field : fields) {
        if (&field == fieldPtr) {
            break;
        }
        if (field.filePath == errFileName) {
            continue;
        }

        localLine += field.linesCount;
    }


    std::string result_err = std::filesystem::absolute(errFileName).string() + ":" + TO_STR(globalLine - localLine) + ":" + TO_STR(localColumn);

    m_ErrorLog.erase(i, lineStr.size() + columnStr.size() + 1);
    m_ErrorLog.insert(i, result_err);
}

u0 ShaderCompilerGL::Compile(Shader* shader) {
    ShaderGL* shaderInstance = (ShaderGL*)shader;

    auto shaderFields = preprocessAndDivideFile(shaderInstance->m_FilePath);
    for (i32 i = precompiledOptions.size() - 1; 0 <= i; i--) {
        shaderFields.insert(shaderFields.begin(),
            (PreProcessor::FileField) {
                .filePath = "PREPROCESS_DEFINITION_" + TO_STR(i),
                .content = precompiledOptions[i],
                .linesCount = 1
            }
        );
    }

    std::string resultSrc;
    for (const auto& field : shaderFields) {
        resultSrc += field.content;
    }

    if (printPreprocessedFiles) {
        std::ofstream file(shader->m_FilePath + ".txt");
        file << resultSrc;
        file.close();
    }

    /*  LOG EXAMPLE
     * GLSL LOG:
     * ERROR: 0:14: 'uniform' : syntax error: syntax error
     */

    const char* resultCSTR = resultSrc.c_str();
    GlCall(glShaderSource(shaderInstance->m_Id, 1, &resultCSTR, nullptr));
    GlCall(glCompileShader(shaderInstance->m_Id));
    if (CheckShaderErrors(shaderInstance) == -1) {
        std::string columnStr;
        std::string lineStr;

        u32 errCoordLen = 0;
        u32 doublePoint = 0;
        for (u32 i = 0; i < m_ErrorLog.size(); i++, errCoordLen++) {
            if (symEqual(&m_ErrorLog[i], "ERROR: ", 7)) {
                convertErrorLogToReadable(shaderFields, i);
            }
        }

        LOGERR("GLSL LOG:\n" + m_ErrorLog);

        m_ErrorLog.clear();
    }
}

i32 ShaderCompilerGL::CheckShaderErrors(Shader* shader) {
    using namespace std::string_literals;
    ShaderGL* shaderInstance = (ShaderGL*)shader;
    int result;
    GlCall(glGetShaderiv(shaderInstance->m_Id, GL_COMPILE_STATUS, &result));
    if (!result) {
        int length;
        GlCall(glGetShaderiv(shaderInstance->m_Id, GL_INFO_LOG_LENGTH, &length));
        char* message = (char*)malloc(length);
        GlCall(glGetShaderInfoLog(shaderInstance->m_Id, length, &length, message));
        LOGERR("SHADER : Failed to compile "s + getShaderTypeInStr(shaderInstance->m_ShaderType) + " shader!");
        m_ErrorLog = message;
        free(message);
        return -1;
    }
    return 0;
}


ShaderProgramGL& ShaderProgramGL::operator=(ShaderProgramGL&& other) {
    m_ShaderProgram = other.m_ShaderProgram;
    m_AttachedShaders = std::move(other.m_AttachedShaders);
    m_UniformLocations = std::move(other.m_UniformLocations);

    other.m_ShaderProgram = 0;

    return *this;
}

ShaderProgramGL& ShaderProgramGL::operator=(const ShaderProgramGL& other) {
    m_ShaderProgram = other.m_ShaderProgram;
    m_AttachedShaders = other.m_AttachedShaders;
    m_UniformLocations = other.m_UniformLocations;

    return *this;
}

ShaderProgramGL::ShaderProgramGL() {
    m_ShaderProgram = glCreateProgram();
}

ShaderProgramGL::~ShaderProgramGL() {
    UnBind();
    GlCall(glDeleteProgram(m_ShaderProgram));
}

u0 ShaderProgramGL::LinkProgram() {
    if (m_ShaderProgram != 0) {
        UnBind();
        GlCall(glDeleteProgram(m_ShaderProgram));
        glClearError();
        m_ShaderProgram = glCreateProgram();
        GL_LOG_ERROR();
    }

    for (auto& shader : m_AttachedShaders) {
        if (shader) {
            ShaderGL* shaderInstance = (ShaderGL*)shader;
            GlCall(glAttachShader(m_ShaderProgram, shaderInstance->m_Id));
        } else {
            LOGERR("Shader Linker: shader is dead!");
        }
    }

    GlCall(glLinkProgram(m_ShaderProgram));
    CheckLinkingErrors();
}

i32 ShaderProgramGL::CheckLinkingErrors() const {
    int result;
    GlCall(glGetProgramiv(m_ShaderProgram, GL_LINK_STATUS, &result));
    if (!result) {
        int length;
        GlCall(glGetProgramiv(m_ShaderProgram, GL_INFO_LOG_LENGTH, &length));
        char* message = (char*)malloc(length * sizeof(char));
        GlCall(glGetProgramInfoLog(m_ShaderProgram, length, nullptr, message));
        LOGERR("SHADER PROGRAM: Failed to link program!");
        free(message);
    }
}

u0 ShaderProgramGL::AttachShader(const Shader* shader) {
    m_AttachedShaders.push_back(shader);
}

u0 ShaderProgramGL::Bind() const {
    if (m_ShaderProgram == 0)
        LOGWARN("SHADER PROGRAM: This sp doesn't exist!"); // TODO: improve this log in a future

    assert(m_ShaderProgram != 0);

    GlCall(glUseProgram(m_ShaderProgram));
}

u0 ShaderProgramGL::UnBind() const {
    GlCall(glUseProgram(0));
}

u0 ShaderProgramGL::ClearShaders() {
    m_AttachedShaders.clear();
}




int ShaderProgramGL::GetUniformLocation(const std::string& name) const {
    if (m_UniformLocations.find(name) == m_UniformLocations.end())
        m_UniformLocations[name] = glGetUniformLocation(m_ShaderProgram, name.c_str());

    return m_UniformLocations[name];
}

u0 ShaderProgramGL::SetInt(const std::string& name, int value) const {
    Bind();
    GlCall(glUniform1i(GetUniformLocation(name), value));
    UnBind();
}

u0 ShaderProgramGL::SetFloat(const std::string& name, float value) const {
    Bind();
    GlCall(glUniform1f(GetUniformLocation(name), value));
    UnBind();
}

u0 ShaderProgramGL::SetFloat2(const std::string& name, const Point2& value) const {
    Bind();
    GlCall(glUniform2f(GetUniformLocation(name), value.x, value.y));
    UnBind();
}

u0 ShaderProgramGL::SetIntArray(const std::string& name, uint32_t count, const int* value) const {
    Bind();
    GlCall(glUniform1iv(GetUniformLocation(name), count, value));
    UnBind();
}

u0 ShaderProgramGL::SetMatrixFloat4(const std::string& name, const float* value_ptr) const {
    Bind();
    GlCall(glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, value_ptr));
    UnBind();
}
