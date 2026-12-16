#include <random>

#include "game.h"
#include "Test/vladoom/utils.h"

static u0 updateGunUvs(vladlib::Entity& gunEntity, GUNS_TYPE pickedGun, u32 animNum) {
    Rectanglei gun = GUNS;

    gun.x = GUNS.x + animNum * GUNS.width;
    gun.y = GUNS.y + (i32)pickedGun * GUNS.height;

    gunEntity.material.uvCoordinates = {
        {gun.x,             gun.y             },
        {gun.x + gun.width, gun.y             },
        {gun.x + gun.width, gun.y + gun.height},
        {gun.x,             gun.y + gun.height},
    };
}

static f32 getCurrentWaitTime(GUNS_TYPE gunType, u32 frame) {
    switch (gunType) {
        case GUNS_TYPE::KNIFE: return 0.08;
        case GUNS_TYPE::PISTOL: return (frame >= 2) ? (0.12f / 1.2f) : 0.12f;
        case GUNS_TYPE::RIFLE: return (frame == 2 || frame == 3) ? (0.2f / 2) : 0.2f;
        default: return 0.06f;
    }

    return 0;
}

static bool advanceGunAnimation(GUNS_TYPE gunType, u32& frame, bool isShooting) {
    using namespace timeStuff;
    if (gunType == GUNS_TYPE::MINIGUN) {
        if (isShooting && frame == 0) {
            frame = 1;
            return false;
        }

        if (isShooting && frame == 3) {
            frame = 2;
            return true;
        }

        if (frame > 0) {
            frame += 1;
            if (frame == 2 || frame == 3) return true;
        }
    } else {
        if (isShooting && frame == 0) {
            frame = 1;
            return false;
        }

        if (frame > 0) {
            frame += 1;

            if (gunType != GUNS_TYPE::KNIFE && frame == 2) return true;
        }
    }
    return false;
}

u0 gunShootEvent(Player& player, vladlib::Entity& gunEntity, bool isShooting) {
    Rectanglei gun = GUNS;

    auto& pickedGun = *player.inventory[(i32)player.pickedGunType];

    bool isTimePassed = getCurrentWaitTime(player.pickedGunType, pickedGun.currentFrame) <= timeStuff::getPassedTime(pickedGun.waitTime);

    if (!player.isReadyToShoot && isTimePassed) {
        player.isReadyToShoot = true;
    }

    isShooting = isShooting && (player.pickedGunType == GUNS_TYPE::KNIFE || player.bullets > 0);
    if (player.isReadyToShoot) {
        pickedGun.waitTime = timeStuff::now();
        player.isReadyToShoot = false;
        if (advanceGunAnimation(player.pickedGunType, pickedGun.currentFrame, isShooting)) {
            player.bullets--;
        }
    }

    pickedGun.currentFrame %= 5;
    updateGunUvs(gunEntity, player.pickedGunType, pickedGun.currentFrame);
}

u0 updatePlayerFace(PlayerFace* face, i32 hitPoints) {
    if (timeStuff::getPassedTime(face->updateTimer) < face->updateFrequency) {
        return;
    }
    face->updateTimer = timeStuff::now();

    static std::random_device dev;
    static std::mt19937 rng(dev());
    static std::uniform_int_distribution<std::mt19937::result_type> dist6(1, 3);

    face->phase = dist6(rng);

    const float delta = 100.f / 7;
    glm::uvec2 current_face {(u32)((100 - hitPoints) / delta) % 4, 0};
    if (hitPoints / delta < 3.f) {
        current_face.y = 1;
    }

    if (hitPoints <= 0.f) {
        current_face.x = 3;
        current_face.y = 1;
        face->phase = 2;
    }

    float x0 = face->phase + current_face.x * 3 * (1 + PlayerFace::W) + PlayerFace::W * (face->phase - 1);
    float x1 = face->phase + current_face.x * 3 * (1 + PlayerFace::W) + PlayerFace::W * face->phase;
    float y0 = 43 + current_face.y * (PlayerFace::H + 2);
    float y1 = 73 + current_face.y * (PlayerFace::H + 2);

    face->playerFace.material.uvCoordinates = {
        {x0, y0},
        {x1, y0},
        {x1, y1},
        {x0, y1},
    };
}
