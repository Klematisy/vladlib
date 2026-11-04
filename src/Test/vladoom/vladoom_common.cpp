#include <random>

#include "vladoom_common.h"

u0 gunShootEvent(Player& player, vladlib::Entity& gunEntity, bool isShooting) {
    Rectanglei gun = GUNS;

    auto updateUvs = [&](u32 animNum) {
        gun.x = GUNS.x + animNum * GUNS.width;
        gun.y = GUNS.y + (i32)player.pickedGun * GUNS.height;

        gunEntity.material.uvCoordinates = {
            {gun.x,             gun.y             },
            {gun.x + gun.width, gun.y             },
            {gun.x + gun.width, gun.y + gun.height},
            {gun.x,             gun.y + gun.height},
        };
    };

    auto& pickedGun = *player.inventory[(i32)player.pickedGun];

    f32 waitTime = 0.06f;
    switch (player.pickedGun) {
        case GUNS_TYPE::KNIFE:
            waitTime = 0.06f;
            break;
        case GUNS_TYPE::PISTOL:
            waitTime = 0.12f;
            if (pickedGun.currentAnimFrame >= 2)
                waitTime /= 1.5f;
            break;
        case GUNS_TYPE::RIFLE:
            waitTime = 0.2f;
            if (pickedGun.currentAnimFrame == 2 || pickedGun.currentAnimFrame == 3)
                waitTime /= 2;
            break;
        case GUNS_TYPE::MINIGUN:
            waitTime = 0.1f;
            break;
    }

    using namespace timeStuff;
    if (player.pickedGun == GUNS_TYPE::MINIGUN) {
        if (isShooting && player.bullets > 0) {
            if (pickedGun.currentAnimFrame == 0 && (getPassedTime(pickedGun.waitTime) >= waitTime)) {
                pickedGun.currentAnimFrame = 1;
                pickedGun.waitTime = now();
            }

            if (pickedGun.currentAnimFrame == 3 && (getPassedTime(pickedGun.waitTime) >= waitTime)) {
                pickedGun.currentAnimFrame = 2;
                pickedGun.waitTime = now();
            }
        }

        if ((getPassedTime(pickedGun.waitTime) >= waitTime) && pickedGun.currentAnimFrame > 0) {
            pickedGun.currentAnimFrame += 1;
            pickedGun.waitTime = now();
            if (pickedGun.currentAnimFrame == 2 || pickedGun.currentAnimFrame == 3)
                player.bullets -= 1;
        }
    } else {
        if (isShooting && pickedGun.currentAnimFrame == 0 && (getPassedTime(pickedGun.waitTime) >= waitTime) && player.bullets > 0) {
            pickedGun.currentAnimFrame = 1;
            pickedGun.waitTime = now();
        }

        if ((getPassedTime(pickedGun.waitTime) >= waitTime) && pickedGun.currentAnimFrame > 0) {
            pickedGun.currentAnimFrame += 1;
            pickedGun.waitTime = now();

            if (player.pickedGun != GUNS_TYPE::KNIFE && pickedGun.currentAnimFrame == 2)
                player.bullets -= 1;
        }
    }



    pickedGun.currentAnimFrame %= 5;
    updateUvs(pickedGun.currentAnimFrame);
}

u0 PlayerFace::Update(i32 hitPoints) {
    if (timeStuff::getPassedTime(updateTimer) < updateFrequency) {
        return;
    }
    updateTimer = timeStuff::now();

    static std::random_device dev;
    static std::mt19937 rng(dev());
    static std::uniform_int_distribution<std::mt19937::result_type> dist6(1, 3);

    phase = dist6(rng);

    const float delta = 100.f / 7;
    glm::uvec2 current_face {(u32)((100 - hitPoints) / delta) % 4, 0};
    if (hitPoints / delta < 3.f) {
        current_face.y = 1;
    }

    if (hitPoints <= 0.f) {
        current_face.x = 3;
        current_face.y = 1;
        phase = 2;
    }

    float x0 = phase + current_face.x * 3 * (1 + PlayerFace::W) + PlayerFace::W * (phase - 1);
    float x1 = phase + current_face.x * 3 * (1 + PlayerFace::W) + PlayerFace::W * phase;
    float y0 = 43 + current_face.y * (PlayerFace::H + 2);
    float y1 = 73 + current_face.y * (PlayerFace::H + 2);

    playerFace.material.uvCoordinates = {
        {x0, y0},
        {x1, y0},
        {x1, y1},
        {x0, y1},
    };
}
