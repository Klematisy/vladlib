#pragma once

#include <cstdint>
#include <string>

#include "GraphicsAPI/common.h"
#include "Logger/logger.h"

#include "GraphicsAPI/graphics_api.h"
#include "DrawUtils/entity.h"
#include "nlohmann/json.hpp"
#include "utils.h"

#include "glm/ext.hpp"

struct TextureTiles {
    struct Tile {
        const char* name;
        i32 value;
    };
    static constexpr u32 TILES_COUNT = 6;
    const Tile tiles[TILES_COUNT]
    {
        { .name = "floor",     .value = 110 },
        { .name = "celling",   .value = 111 },
        { .name = "blueRock",  .value = 14  },
        { .name = "Hitler",    .value = 97  },
        { .name = "doorFrame", .value = 100 },
        { .name = "door",      .value = 98  },
    };

    static i32 getTileNum(const char* key) {
        static TextureTiles instance;
        auto& tiles = instance.tiles;
        for (u32 i = 0; i < TILES_COUNT; i++) {
            if (strcmp(tiles[i].name, key) == 0) {
                return tiles[i].value;
            }
        }
        return -1;
    }
};


class LoadedImages {
PUBLIC
    struct Image {
        const char* name;
        const char* path;
        gapi::ImageInfo value;
    };

    inline static LoadedImages& Get() {
        static LoadedImages instance;
        return instance;
    }

    inline const gapi::ImageInfo& getTileNum(const char* key) {
        for (u32 i = 0; i < 3; i++) {
            if (strcmp(m_Images[i].name, key) == 0) {
                return m_Images[i].value;
            }
        }

        assert(0);
        return {};
    }

PRIVATE
    std::array<Image, 3> m_Images = std::array<Image, 3>({
        { .name = "walls", .path = "resources/images/atlas.png" },
        { .name = "guns" , .path = "resources/images/guns.png"  },
        { .name = "hud"  , .path = "resources/images/hud.png"   }
    });
};


struct Door {
PUBLIC
    enum STATE {OPENING, CLOSING, STAYING};

    Door() = default;

    Door(int x, int z, float orientation, i32* collision);
    bool CanBeClosed(const glm::vec3& playerPos);
    u0 Update(const glm::vec3& playerPos);
    u0 Open();

READONLY
    vladlib::Entity r_DoorEntity;
PRIVATE
    glm::vec3 m_DeltaPosition {0.f};
    STATE m_DoorState = STAYING;
    timeStuff::Time m_StayingTimer;
    i32* m_Collision = nullptr;
};


struct Level {
    HeapArray<i32> collisionsField {};
    int mapW = 0;
    int mapH = 0;
    std::vector<Door> doors;

    vladlib::Entity location;
};

vladlib::Mesh BakeTransformIntoMesh(const vladlib::Mesh& m, const vladlib::Transform& t);
vladlib::Mesh merge(const vladlib::Mesh& m1, const vladlib::Mesh& m2);

u0 initMeshes();
u0 initLevel(Level* level, const nlohmann::json& location);
u0 LoadTextures();
