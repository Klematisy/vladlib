#pragma once

#include <functional>

#include "vladlib/GraphicsAPI/graphics_api_types.h"
#include "vladlib/environment.h"
#include "glm/ext.hpp"
#include "shader.h"

VLADLIB_NAMESPACE_OPEN
    struct Material {
        const gapi::ImageInfo* image = nullptr;
        const vladlib::Shader* shader = nullptr;

        std::vector<glm::vec4> colors;
        std::vector<glm::vec2> uvCoordinates;
    };

    struct Mesh {
        friend class MeshBaker;

        Mesh() = default;
        Mesh(const Mesh&) = default;
        Mesh(Mesh&& other) noexcept;

        Mesh& operator=(const Mesh&) = default;
        Mesh& operator=(Mesh&& other) noexcept;

        Mesh(const std::vector<glm::vec3>& vertices,
            const std::vector<u32>& indices);

    public:
        std::vector<glm::vec3> points;
        std::vector<u32> indices;
        gapi::RENDERER_TYPE rendererType = gapi::RENDERER_TYPE::TRIANGLES;
    };

    struct Transform {
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 rotation {0};
        glm::vec3 scale {1};
        glm::vec3 deltaPivot {0};
    };


    class MeshFactory {
    public:
        static MeshFactory& Get();

        u0 AddMesh(const std::string& name, std::function<Mesh()> functor);
        Mesh CreateMesh(const std::string& name);
    private:
        u0 init_quad();
        u0 init_cube();

        MeshFactory();
        std::unordered_map<std::string, std::function<Mesh()>> m_Meshes;
    };

    struct Entity {
        Mesh mesh;
        Transform transform;
        Material material;
    };
VLADLIB_NAMESPACE_CLOSE
