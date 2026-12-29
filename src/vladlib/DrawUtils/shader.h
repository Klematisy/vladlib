#pragma once

#include <vector>
#include <cstring>

#include "vladlib/GraphicsAPI/graphics_api_types.h"
#include "vladlib/environment.h"

VLADLIB_NAMESPACE_OPEN

class Shader {
public:
    u0 Init();

    u0 AddSrcFile(const char* filePath, gapi::SHADER_TYPE types = (gapi::SHADER_TYPE::VERTEX | gapi::SHADER_TYPE::FRAGMENT));
    u0 Compile();
    u0 HotReload();
    bool IsValid() const;
    const gapi::ShaderProgram* GetShaderProgram() const;
private:
    u32 m_AddedCount = 0;
    gapi::ShaderCompilerPTR m_Compiler = nullptr;

    std::vector<std::pair<const char*, gapi::SHADER_TYPE>> m_Shaders;
    gapi::ShaderProgramPTR m_Program;
};

VLADLIB_NAMESPACE_CLOSE
