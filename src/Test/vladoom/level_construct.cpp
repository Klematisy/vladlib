#include "level_construct.h"
#include "vladlib/DrawUtils/glm/ext.hpp"

static u0 addWallUvMap(std::vector<glm::vec2>& vector, int tileNum) {
    vector.emplace_back(64.0f * (f32) ((tileNum % 6) + 1), 64.0f * (f32) ((tileNum / 6) + 1));
    vector.emplace_back(64.0f * (f32) ((tileNum % 6) + 1), 64.0f * (f32)  (tileNum / 6));
    vector.emplace_back(64.0f * (f32)  (tileNum % 6),      64.0f * (f32)  (tileNum / 6));
    vector.emplace_back(64.0f * (f32)  (tileNum % 6),      64.0f * (f32) ((tileNum / 6) + 1));
}

Door::Door(i32 x, i32 z, f32 orientation, i32* collision) {
    assert(collision);
    m_Collision = collision;
    r_DoorEntity.mesh = vladlib::MeshFactory::Get().CreateMesh("quad_tube");

    r_DoorEntity.transform.position = {x - 0.5f, 0, z + 0.5f};
    r_DoorEntity.transform.deltaPivot = {0.5f, 0.5f, 0.5f};
    r_DoorEntity.transform.scale = {0.08f, 1, 1};
    r_DoorEntity.transform.rotation.y = orientation;

    auto& uv = r_DoorEntity.material.uvCoordinates;
    addWallUvMap(uv, TextureTiles::getTileNum("door"));
    std::reverse(uv.begin(), uv.end());

    r_DoorEntity.material.image = &LoadedImages::Get().getLoadedImage("walls");
}

u0 Door::Open() {
    m_DoorState = OPENING;
}

bool Door::_CanBeClosed(const LevelCreatures& creatures) {
    auto doorPos = r_DoorEntity.transform.position - m_DeltaPosition;
    i32 x1 = doorPos.x, z1 = doorPos.z;

    bool result = true;

    auto& pPos = creatures.player.transform.position;
    i32 x = pPos.x, z = pPos.z;
    result = (x != x1 || z != z1) && (timeStuff::getPassedTime(m_StayingTimer) >= 5.f);
    if (!result) 
        return false;
    
    for (auto& c : creatures.soliders) {
        x = c.transform.position.x, z = c.transform.position.z;
        result = (x != x1 || z != z1) && (timeStuff::getPassedTime(m_StayingTimer) >= 5.f);
        if (!result) 
            return false;
    }

    return true;
}

u0 Door::Update(const LevelCreatures& creatures) {
    const float spd = 1.5f * timeStuff::spf;

    float rotation = r_DoorEntity.transform.rotation.y;
    float dx = sin(glm::radians(rotation)) * spd;
    float dz = cos(glm::radians(rotation)) * spd;

    auto& pos = r_DoorEntity.transform.position;
    if (m_DoorState == OPENING) {
        if (glm::length(m_DeltaPosition) > 1.01f) {
            m_DoorState = STAYING;
            m_StayingTimer = timeStuff::now();
            *m_Collision = 0;
            return;
        }

        pos.x += dx;
        pos.z += dz;

        m_DeltaPosition.x += dx;
        m_DeltaPosition.z += dz;
    } else if (m_DoorState == CLOSING) {
        *m_Collision = DOOR_COL;

        if (glm::length(m_DeltaPosition) <= 0.01f) {
            m_DoorState = STAYING;
            return;
        }

        pos.x -= dx;
        pos.z -= dz;

        m_DeltaPosition.x -= dx;
        m_DeltaPosition.z -= dz;
    } else if (_CanBeClosed(creatures)) {
        m_DoorState = CLOSING;
    }
}



vladlib::Mesh bakeTransformIntoMesh(const vladlib::Mesh& m, const vladlib::Transform& t) {
    glm::mat4 tm(1.0f);
    glm::vec3 deltaPivot = t.deltaPivot;

    tm = glm::translate(tm, t.position);

    tm = glm::rotate(tm, glm::radians(t.rotation.x), glm::vec3(1, 0, 0));
    tm = glm::rotate(tm, glm::radians(t.rotation.y), glm::vec3(0, 1, 0));
    tm = glm::rotate(tm, glm::radians(t.rotation.z), glm::vec3(0, 0, 1));

    tm = glm::scale(tm, t.scale);
    tm = glm::translate(tm, -deltaPivot);

    std::vector<glm::vec3> points(m.points.size());
    for (uint32_t i = 0; i < points.size(); i++) {
        glm::vec4 point = {m.points[i], 1.0f};
        points[i] = tm * point;
    }

    return {points, m.indices};
}

u0 initMeshes() {
    using namespace vladlib;
    MeshFactory::Get().AddMesh("quad_tube", std::function<Mesh()>([]()
        {
            return Mesh({
                { 0.0f, 0.0f, 0.0f },
                { 0.0f, 1.0f, 0.0f },
                { 1.0f, 1.0f, 0.0f },
                { 1.0f, 0.0f, 0.0f },

                { 0.0f, 0.0f, 1.0f },
                { 0.0f, 1.0f, 1.0f },
                { 1.0f, 1.0f, 1.0f },
                { 1.0f, 0.0f, 1.0f },

                { 0.0f, 0.0f, 0.0f },
                { 0.0f, 1.0f, 0.0f },
                { 0.0f, 1.0f, 1.0f },
                { 0.0f, 0.0f, 1.0f },

                { 1.0f, 0.0f, 0.0f },
                { 1.0f, 1.0f, 0.0f },
                { 1.0f, 1.0f, 1.0f },
                { 1.0f, 0.0f, 1.0f },
            }, {
                0, 1, 2, 2, 3, 0,
                4, 5, 6, 6, 7, 4,

                8,  9,  10, 10, 11, 8,
                12, 13, 14, 14, 15, 12,
            });
        })
    );

    MeshFactory::Get().AddMesh("door_frame", std::function<Mesh()>([]()
       {
           return Mesh({
               { 0.0f, 0.0f, 0.0f },
               { 0.0f, 1.0f, 0.0f },
               { 1.0f, 1.0f, 0.0f },
               { 1.0f, 0.0f, 0.0f },

               { 0.0f, 0.0f, 1.0f },
               { 0.0f, 1.0f, 1.0f },
               { 1.0f, 1.0f, 1.0f },
               { 1.0f, 0.0f, 1.0f },
           }, {
               0, 1, 2, 2, 3, 0,
               4, 5, 6, 6, 7, 4,
           });
       })
    );
}

vladlib::Mesh merge(const vladlib::Mesh& m1, const vladlib::Mesh& m2) {
    vladlib::Mesh result;
    const auto& p1 = m1.points;
    const auto& p2 = m2.points;
    u32 polygon_inds[] = {0, 1, 2, 2, 3, 0};
    u32 maxIndex = 0;

    Polygon4 polygon1, polygon2;
    std::vector<Polygon4> polygons_to_remove;

    for (u32 i = 0; i < p1.size(); i+=4) {
        for (u32 j = 0; j < p2.size(); j+=4) {
            polygon1.Clear();
            polygon2.Clear();

            for (u32 k = 0; k < 4; k++) {
                polygon1.AddPoint(p1[i + k]);
                polygon2.AddPoint(p2[j + k]);
            }

            if (polygon1 == polygon2) {
                polygons_to_remove.push_back(polygon1);
                polygons_to_remove.push_back(polygon2);
            }
        }
    }

    auto addMesh = [&](const std::vector<glm::vec3>& points) {
        Polygon4 tempPolygon;
        for (u32 i = 0; i < points.size(); i+=4) {
            tempPolygon.Clear();
            for (u32 k = 0; k < 4; k++) {
                tempPolygon.AddPoint(points[i + k]);
            }

            bool polygonDeleted = false;
            for (auto& polygon : polygons_to_remove) {
                if (polygon == tempPolygon) {
                    polygonDeleted = true;
                    break;
                }
            }

            if (!polygonDeleted) {
                for (u32 k = 0; k < 4; k++)
                    result.points.push_back(points[i + k]);

                for (u32 polygon_ind : polygon_inds)
                    result.indices.push_back(maxIndex + polygon_ind);
                maxIndex += 4;
            }
        }
    };

    addMesh(p1);
    addMesh(p2);

    return std::move(result);
}

//TODO: нужна новая идея сюда
u0 initLevelLandscape(Level* level, const nlohmann::json& location) {
    using namespace vladlib;

    level->mapW = location["info"]["width"];
    level->mapH = location["info"]["height"];
    level->collisionsField.Resize(level->mapW * level->mapH);

    auto& uvCords = level->location.material.uvCoordinates;
    // level->location.transform.deltaPivot.x = 1.0f;
    level->location.transform.deltaPivot.y = 0.5f;
    // level->location.transform.deltaPivot.z = 0.5f;
    vladlib::Mesh& mainMesh = level->location.mesh;
    const auto& blocks = location["blocks"];

    for (const auto& block : blocks) {
        Mesh newMesh;
        Transform transform;
        i32 x = block["x"];
        i32 z = block["y"];
        transform.position = {x, 0, z};


        if (block["type"] == "Wall") {
            level->collisionsField[z * level->mapW - x] = WALL_COL;
            newMesh = MeshFactory::Get().CreateMesh("quad_tube");
            transform.deltaPivot = {1.f, 0, 0};
            newMesh = bakeTransformIntoMesh(newMesh, transform);
        } else if (block["type"] == "Door") {
            level->collisionsField[z * level->mapW - x] = DOOR_COL;
            newMesh = MeshFactory::Get().CreateMesh("door_frame");
            f32 rotation = (block["orientation"] == "AxisX") ? 90.0f : 0.0f;

            transform.position.x -= 0.5f;
            transform.position.z += 0.5f;

            transform.deltaPivot = {0.5f, 0.0f, 0.5f};
            transform.rotation.y = rotation;

            level->doors.emplace_back(x, z, rotation, level->collisionsField.data() + (z * level->mapW - x));

            newMesh = bakeTransformIntoMesh(newMesh, transform);
        }

        mainMesh = merge(mainMesh, newMesh);
    }

    std::string tileName;

    for (const auto& block : blocks) {
        Mesh newMesh;
        i32 x = block["x"];
        i32 y = block["y"];

        u32 polygonsCount = 0;
        if (block["type"] != "Door") {
            newMesh = MeshFactory::Get().CreateMesh("quad_tube");
            for (auto& point : newMesh.points) {
                point.x += (f32)x - 1.f;
                point.z += (f32)y;
            }

            tileName = block["tileName"];
            for (u32 i = 0; i < mainMesh.points.size(); i += 4) {
                for (u32 j = 0; j < newMesh.points.size(); j += 4) {
                    bool polygonsAreEqual = true;
                    for (u32 k = 0; k < 4; k++) {
                        if (mainMesh.points[i + k] != newMesh.points[j + k]) {
                            polygonsAreEqual = false;
                            break;
                        }
                    }

                    if (polygonsAreEqual)
                        polygonsCount++;
                }
            }
        } else {
            newMesh = MeshFactory::Get().CreateMesh("door_frame");
            for (auto& point : newMesh.points) {
                point.x += (f32)x - 1.f;
                point.z += (f32)y - 0.5f;
            }
            polygonsCount = 2;
            tileName = "doorFrame";
        }

        i32 textureNum = TextureTiles::getTileNum(tileName.c_str());
        for (u32 i = 0; i < polygonsCount; i++)
            addWallUvMap(uvCords, textureNum);
    }


    for (const auto& door_plane : blocks) {
        if (door_plane["type"] != "Door") continue;

        Mesh newMesh = MeshFactory::Get().CreateMesh("door_frame");
        Transform transform;

        f32 x = door_plane["x"];
        f32 z = door_plane["y"];
        f32 rotation = (door_plane["orientation"] == "AxisX") ? 90.0f : 0.0f;
        transform.position = {x - 0.5f, 0, z + 0.5f};
        transform.deltaPivot = {0.5f, 0, 0.5f};
        transform.rotation.y = rotation;

        newMesh = bakeTransformIntoMesh(newMesh, transform);

        mainMesh = merge(mainMesh, newMesh);
    }

    Primitive floor, celling;
    floor.mesh = MeshFactory::Get().CreateMesh("plane");
    floor.transform.deltaPivot.x = 0.5f;
    floor.transform.deltaPivot.z = 0.5f;

    floor.transform.scale = {level->mapW, 1, level->mapH};
    floor.transform.position = {-level->mapW / 2.f, 0.f, level->mapH / 2.f};

    celling = floor;
    celling.transform.position.y = 1.f;

    floor.mesh = bakeTransformIntoMesh(floor.mesh, floor.transform);
    celling.mesh = bakeTransformIntoMesh(celling.mesh, celling.transform);

    mainMesh = merge(mainMesh, floor.mesh);
    mainMesh = merge(mainMesh, celling.mesh);

    addWallUvMap(level->location.material.uvCoordinates, TextureTiles::getTileNum("floor"));
    addWallUvMap(level->location.material.uvCoordinates, TextureTiles::getTileNum("celling"));

    level->location.material.image = &LoadedImages::Get().getLoadedImage("walls");
}

u0 LoadTextures() {
    auto& images = LoadedImages::Get().m_Images;
    for (auto& image : images) {
        image.value.Init(image.path);
    }
}
