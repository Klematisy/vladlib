#include "batch.h"
#include "vladlib/GraphicsAPI/graphics_api_types.h"
#include "texture_atlas.h"

#include "glm/ext.hpp"

using namespace vladlib;

glm::mat4 CalculateTransformMatrix(const Transform& t) {
    glm::mat4 tm(1.0f);
    glm::vec3 deltaPivot = t.deltaPivot;

    tm = glm::translate(tm, t.position);

    tm = glm::rotate(tm, glm::radians(t.rotation.x), glm::vec3(1, 0, 0));
    tm = glm::rotate(tm, glm::radians(t.rotation.y), glm::vec3(0, 1, 0));
    tm = glm::rotate(tm, glm::radians(t.rotation.z), glm::vec3(0, 0, 1));

    tm = glm::scale(tm, t.scale);
    tm = glm::translate(tm, -deltaPivot);
    return tm;
}

gapi::Point3 vecToPoint(const glm::vec3& a) {
    return {a.x, a.y, a.z};
}

gapi::Point4 vecToPoint(const glm::vec4& a) {
    return {a.x, a.y, a.z, a.a};
}

u0 entityToVertices(const Entity& e, const TexInfoConstRef& texInfoRef, std::vector<gapi::Vertex>& result) {
    if (e.mesh.points.empty()) return;

    TexInfo texInfo;
    if (texInfoRef.IsValid()) {
        texInfo = *texInfoRef;
    } else {
        texInfo = TexInfo::SimpleTex();
    }

    ArrayObject<glm::vec3> pointsArr {(glm::vec3*)e.mesh.points.data(),            (u32)e.mesh.points.size()           };
    ArrayObject<glm::vec2> uvArr     {(glm::vec2*)e.material.uvCoordinates.data(), (u32)e.material.uvCoordinates.size()};
    ArrayObject<glm::vec4> colorsArr {(glm::vec4*)e.material.colors.data(),        (u32)e.material.colors.size()       };

    u32 imageWidth = 1;
    u32 imageHeight = 1;
    if (auto i = e.material.image) {
        imageWidth = i->r_Width;
        imageHeight = i->r_Height;
    }

    glm::vec4 basicColor(1.0f);
    glm::vec2 std_uv_cords[4] {
        { 0,          0           },
        { imageWidth, 0           },
        { imageWidth, imageHeight },
        { 0,          imageHeight },
    };

    if (uvArr.size == 0) {
        uvArr = {std_uv_cords, 4};
    }

    glm::mat4 transform = CalculateTransformMatrix(e.transform);

    for (u32 i = 0; i < pointsArr.size; i++) {
        f32 uvx = uvArr.data[i % uvArr.size].x;
        uvx = (uvx == -1) ? imageWidth : uvx;

        f32 uvy = uvArr.data[i % uvArr.size].y;
        uvy = (uvy == -1) ? imageHeight : uvy;

        glm::vec3 uvCord = {
                uvx / ((f32) imageWidth),
            1 - uvy / ((f32) imageHeight),
            0
        };
        glm::vec4 col = (i < colorsArr.size) ? colorsArr.data[i] : basicColor;

        uvCord.x  = (uvCord.x == 1) ? 1.0f : std::fmodf(uvCord.x, 1);
        uvCord.x *= texInfo.atlasBounds.width;
        uvCord.x += texInfo.atlasBounds.x;

        uvCord.y  = (uvCord.y == 1) ? 1.0f : std::fmodf(uvCord.y, 1);
        uvCord.y *= texInfo.atlasBounds.height;
        uvCord.y += texInfo.atlasBounds.y;

        uvCord.z = texInfo.atlasSlot;

        glm::vec3 point = (transform * glm::vec4(pointsArr.data[i], 1.0f));
        result.push_back({.pos = vecToPoint(point), .col = vecToPoint(col), .uv = vecToPoint(uvCord)});
    }
}

u0 vladlib::clearItem(gapi::RenderItem& item) {
    item.vertices.clear();
    item.indices.clear();
    item.maxIndex = 0;

    item.shader = nullptr;
    item.texture = nullptr;
    item.renderType = gapi::RENDERER_TYPE::TRIANGLES;
}

u0 vladlib::batchEntityToItem(const Entity& e, TexInfoConstRef& texInfo, gapi::RenderItem& item) {
    entityToVertices(e, texInfo, item.vertices);

    u32& oldMaxIndex = item.maxIndex;
    u32 newMaxIndex = oldMaxIndex;
    for (u32 i = 0; i < e.mesh.indices.size(); i++) {
        u32 el = e.mesh.indices[i] + oldMaxIndex;
        item.indices.push_back(el);
        newMaxIndex = std::max(el, newMaxIndex);
    }

    oldMaxIndex = (e.mesh.indices.size() > 0) ? ++newMaxIndex : 0;
}
