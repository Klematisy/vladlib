#pragma once

#include "DrawUtils/draw.h"
#include "DrawUtils/entity.h"
#include "GraphicsAPI/common.h"
#include "GraphicsAPI/window.h"
#include "level_construct.h"
#include "coroutines.h"
#include "utils.h"
#include <optional>

constexpr Rectanglei NUMS {301, 75, 8, 16};
constexpr Rectanglei GUNS_TABLE {226, 109, 48, 24};
constexpr Rectanglei GUNS {0, 0, 64, 64};

namespace scripts {
    inline u0 wait(coroutine_pointer& coroutine, f32 seconds) {
        float fps = (timeStuff::spf > 0.f) ? (1.f / timeStuff::spf) : 60;
        for (int i = 0; i < fps * seconds; i++) {
            Coroutine::Yield(coroutine);
        }
    }
}

struct Creature {
    glm::vec3 position {0};
    glm::vec3 rotation {0};
    i32 hitPoints = 100;
};

enum class GUNS_TYPE : u8 {KNIFE = 0, PISTOL = 1, RIFLE = 2, MINIGUN = 3};

constexpr u0 operator++(GUNS_TYPE& c, int) {
    c = static_cast<GUNS_TYPE>(static_cast<u8>(c) + 1);
}

constexpr u0 operator%=(GUNS_TYPE& g, u32 i) {
    g = static_cast<GUNS_TYPE>((static_cast<u8>(g)) % i);
}

struct Gun {
    u32 damage = 0;

    timeStuff::Time waitTime;
    u32 currentAnimFrame = 0;
};

struct PlayerFace {
    vladlib::Entity playerFace;
    u32 phase = 0;

    timeStuff::Time updateTimer;
    float updateFrequency = 0.5f;
    u0 Update(i32 hitPoints);

    static constexpr u32 W = 24;
    static constexpr u32 H = 31;
};

struct Hud {
    vladlib::Entity hudBackground;
    vladlib::Entity bulletCount;
    vladlib::Entity scoreCount;
    vladlib::Entity hpCount;
    vladlib::Entity gunTypeTable;
    vladlib::Entity livesCount;
    vladlib::Entity gun;
    PlayerFace face;
};

struct PlayerInterface {
    struct BakedScreen {
        vladlib::FrameBaker baker;
        vladlib::Entity screenEntity;
        u0 Init() {
            baker.Init();
            screenEntity.material.image = &baker.image;
        }
    };

    Hud hud;
    BakedScreen gameplay, result;

    vladlib::Entity blueBackground;
};

struct Player : Creature {
    std::optional<Gun> inventory[4];
    GUNS_TYPE pickedGun = GUNS_TYPE::KNIFE;
    u32 bullets = 99;
    u8 lives = 4;
    u32 score = 0;
};

u0 gunShootEvent(Player& player, vladlib::Entity& gunEntity, bool isShooting);

struct Soldier : Creature {
    enum class STATE {ON_DUTY, SEEK, ATTACK};
};

struct SceneStuff {
    vladlib::SceneRenderer renderer;
    vladlib::PerspectiveCamera perspectiveCam;
    vladlib::OrthographicCamera orthographicCam;
    gapi::WindowPTR window;
};


struct Game {
    bool isRunning = true;

    Level level;
    Player player;
    std::vector<Creature> creatures;
    PlayerInterface interface;
    SceneStuff stuff;
};
