#pragma once
#include "vladoom_common.h"

inline u0 compareFrameBakerWithWindow(PlayerInterface::BakedScreen& bakedScreen, const gapi::Window& w) {
    if (bakedScreen.baker.image.r_Width != w.GetWidth() || bakedScreen.baker.image.r_Height != w.GetHeight()) {
        bakedScreen.baker.image.Init(w.GetWidth(), w.GetHeight(), bakedScreen.baker.image.r_BPP);
    }
}

template<int CHARS_NUM>
inline u0 applyAtlasUVs(int number, std::vector<glm::vec2>& uvs) {
    std::string str = std::to_string(number);
    std::array<Rectanglei, CHARS_NUM> characters;

    constexpr Rectanglei NULL_RECT {NUMS.x, NUMS.y, 1, 1};
    for (auto& ch : characters) {
        ch = NULL_RECT;
    }

    int delta = (characters.size() - str.size());
    for (int i = (str.size() - 1); 0 <= i; i--) {
        int number = str[i] - '0';
        characters[i + delta] = NUMS;
        characters[i + delta].x = NUMS.x + number + number * NUMS.width;
    }

    uvs.clear();
    for (auto& uv : characters) {
        uvs.emplace_back(uv.x,            uv.y            );
        uvs.emplace_back(uv.x + uv.width, uv.y            );
        uvs.emplace_back(uv.x + uv.width, uv.y + uv.height);
        uvs.emplace_back(uv.x,            uv.y + uv.height);
    }
}

inline u0 updateHudData(Hud& hud, Player& player) {
    hud.face.Update(player.hitPoints);

    i32 pickedGun = (i32)player.pickedGun;
    Rectanglei gunTypes = GUNS_TABLE;
    gunTypes.x = GUNS_TABLE.x + (GUNS_TABLE.width + 1) * (i32)(pickedGun / 2);
    gunTypes.y = GUNS_TABLE.y + (GUNS_TABLE.height + 1) * (pickedGun % 2);

    hud.gunTypeTable.material.uvCoordinates = {
        {gunTypes.x,                  gunTypes.y                  },
        {gunTypes.x + gunTypes.width, gunTypes.y                  },
        {gunTypes.x + gunTypes.width, gunTypes.y + gunTypes.height},
        {gunTypes.x,                  gunTypes.y + gunTypes.height},
    };

    applyAtlasUVs<1>(player.lives, hud.livesCount.material.uvCoordinates);
    applyAtlasUVs<6>(player.score, hud.scoreCount.material.uvCoordinates);
    applyAtlasUVs<2>(player.bullets, hud.bulletCount.material.uvCoordinates);
    applyAtlasUVs<3>(player.hitPoints, hud.hpCount.material.uvCoordinates);
}

template<int CHARS_NUM>
inline u0 textToGlyphMeshes(vladlib::Entity& textEntity) {
    std::array<Primitive, CHARS_NUM> nums;
    for (u32 i = 0; i < nums.size(); i++) {
        nums[i].transform.scale = {1.f / (float)nums.size(), 1.f, 1.f};
        nums[i].transform.position = {i / (float)nums.size(), 0.f, 0.f};
        nums[i].mesh = BakeTransformIntoMesh(vladlib::MeshFactory::Get().CreateMesh("dauq"), nums[i].transform);
        textEntity.mesh = merge(textEntity.mesh, nums[i].mesh);
    }
}
