#pragma once

#include <optional>

#include "vladlib/DrawUtils/draw.h"
#include "vladlib/DrawUtils/entity.h"
#include "vladlib/GraphicsAPI/common.h"
#include "vladlib/GraphicsAPI/window.h"
#include "enemy.h"
#include "coroutines.h"
#include "utils.h"

constexpr u32 WALL_COL = 1;
constexpr u32 DOOR_COL = 2;
constexpr u32 DECOS_COL = 3;

constexpr Rectanglei NUMS {301, 75, 8, 16};
constexpr Rectanglei GUNS_TABLE {226, 109, 48, 24};
constexpr Rectanglei GUNS {0, 0, 64, 64};

namespace scripts {
    inline u0 wait(coroutine_pointer& coroutine, f32 seconds) {
        f32 fps = (timeStuff::spf > 0.f) ? (1.f / timeStuff::spf) : 60;
        for (i32 i = 0; i < fps * seconds; i++) {
            Coroutine::Yield(coroutine);
        }
    }
}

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
    u32 currentFrame = 0;
};

struct PlayerFace {
    vladlib::Entity playerFace;
    u32 phase = 0;

    timeStuff::Time updateTimer;
    f32 updateFrequency = 0.5f;

    static constexpr u32 W = 24;
    static constexpr u32 H = 31;
};

u0 updatePlayerFace(PlayerFace* face, i32 hitPoints);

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
        inline u0 Init() {
            baker.Init();
            screenEntity.material.image = &baker.image;
        }
    };

    Hud hud;
    BakedScreen gameplay, result;

    vladlib::Entity blueBackground;
};

struct Player : public Creature {
    std::optional<Gun> inventory[4];
    bool isReadyToShoot = true;
    GUNS_TYPE pickedGunType = GUNS_TYPE::KNIFE;
    u32 bullets = 99;
    u8 lives = 4;
    u32 score = 0;
};

u0 gunShootEvent(Player& player, vladlib::Entity& gunEntity, bool isShooting);


struct SceneStuff {
    vladlib::SceneRenderer renderer;
    vladlib::PerspectiveCamera perspectiveCam;
    vladlib::OrthographicCamera orthographicCam;
    gapi::WindowPTR window;
};

struct LevelCreatures {
    Player player;
    std::vector<Soldier> soliders;
};

struct Door {
PUBLIC
    enum STATE {OPENING, CLOSING, STAYING};

    Door() = default;

    Door(i32 x, i32 z, f32 orientation, i32* collision);
    u0 Update(const LevelCreatures& creatures);
    u0 Open();

READONLY
    vladlib::Entity r_DoorEntity;
PRIVATE
    bool _CanBeClosed(const LevelCreatures& creatures);
    glm::vec3 m_DeltaPosition {0.f};
    STATE m_DoorState = STAYING;
    timeStuff::Time m_StayingTimer;
    i32* m_Collision = nullptr;
};

struct Level {
    LevelCreatures creatures;

    HeapArray<i32> collisionsField {};
    i32 mapW = 0;
    i32 mapH = 0;

    std::vector<Door> doors;
    vladlib::Entity location;
};

struct Game {
    bool isRunning = true;

    Level level;
    PlayerInterface interface;
    SceneStuff stuff;
};
