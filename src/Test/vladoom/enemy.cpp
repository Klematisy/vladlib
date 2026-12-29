#include "enemy.h"
#include "level_construct.h"
#include "utils.h"
#include "game.h"
#include "vladlib/DrawUtils/glm/ext/matrix_transform.hpp"
#include "vladlib/DrawUtils/glm/geometric.hpp"
#include "vladlib/DrawUtils/glm/trigonometric.hpp"

u0 createSolider(Soldier* solider, const glm::vec3& position) {
    solider->viewEntity.mesh = vladlib::MeshFactory::Get().CreateMesh("quad");
    solider->transform.deltaPivot = {0.5f, 0.5f, 0.0f};
    solider->transform.position = position;
    solider->transform.position.z += 0.5f;
    solider->behavior = Enemy::Behavior::DUTY;
    solider->movment = Enemy::Movement::WALKING;
}

glm::vec2 rotateVec2(const glm::vec2& vector, f32 rot) {
    glm::vec3 rotatedVector3 = glm::rotate(glm::mat4(1.0f), glm::radians(-rot), {0, 1, 0}) * glm::vec4(vector.x, 0, vector.y, 1.0f);
    glm::vec2 rotatedVector2(rotatedVector3.x, rotatedVector3.z);
    rotatedVector2.x = std::round(rotatedVector2.x * 1000) / 1000;
    rotatedVector2.y = std::round(rotatedVector2.y * 1000) / 1000;

    return rotatedVector2;
}

constexpr f32 PI = 3.1415926f;

f32 angleBetweenVectors(glm::vec2 v1, glm::vec2 v2) {
    v1 = glm::normalize(v1);
    v2 = glm::normalize(v2);
    return std::round(glm::acos((v1.x*v2.x + v1.y*v2.y)) * 180.f/PI);
}


static f32 soldierDyingTime = 1.5f;

bool collides(Level* level, i32 x, i32 z, u32* colValue) {
    x = (x < 0) ? -x : x;
    if (0 <= x && x < level->mapW && 0 <= z && z < level->mapH) {
        if (colValue) {
            *colValue = level->collisionsField[z * level->mapW + x];
        }
        return level->collisionsField[z * level->mapW + x] == 0;
    }

    return true;
};

static u0 dutyAction(Soldier* soldier, Level* level) {
    auto& t = soldier->transform;
    f32 spd = 0.5f * timeStuff::spf;
    f32 colSpd = spd * 800;
    f32 rotSpd = 40.f * timeStuff::spf;

    f32& rotY = t.rotation.y;
    f32 dx =  sinf(glm::radians(rotY));
    f32 dz = -cosf(glm::radians(rotY));

    if (soldier->movment == Enemy::Movement::ROTATE) {
        if (collides(level, (i32)(t.position.x + dx * colSpd), (i32)t.position.z, nullptr) &&
            collides(level, (i32)t.position.x, (i32)(t.position.z + dz * colSpd), nullptr) &&
            (u32(rotY) % 90 == 0))
        {
            soldier->movment = Enemy::Movement::WALKING;
            rotY = u32(rotY);
        }
        rotY += rotSpd;
        return;
    }

    glm::vec3 oldPos = t.position;
    if (collides(level, (i32)(t.position.x + dx * colSpd), (i32) t.position.z, nullptr))
        t.position.x += dx * spd;

    if (collides(level, (i32)t.position.x, (i32) (t.position.z + dz * colSpd), nullptr))
        t.position.z += dz * spd;

    constexpr f32 EPS = 1e-5;
    if (fabsf(oldPos.x - t.position.x) < EPS && fabsf(oldPos.z - t.position.z) < EPS) {
        soldier->movment = Enemy::Movement::ROTATE;
        rotY += 1;
    }

    return;
}

static u0 searchAction(Soldier* soldier, Level* level) {

    return;
}

static u0 checkAndOpenDoor(Soldier* soldier, Level* level) {
    auto& t = soldier->transform;
    f32 spd = timeStuff::spf;
    f32 colSpd = spd * 40;

    f32 dx =  sinf(glm::radians(t.rotation.y));
    f32 dz = -cosf(glm::radians(t.rotation.y));

    u32 colValue = 0;
    u32 x = soldier->transform.position.x + dx * colSpd;
    u32 z = soldier->transform.position.z + dz * colSpd;
    collides(level, x, z, &colValue);

    // if (colValue == DOOR_COL) {
    //     for (auto& d : level->doors) {
    //         d.Update();
    //     }
    // }
}

u0 updateSoldierData(Soldier* soldier, Level* level) {
    if (soldier->behavior == Enemy::Behavior::DEAD) {
        return;
    }

    if (soldier->hitPoints <= 0 && soldier->behavior != Enemy::Behavior::DYING) {
        soldier->processTime = timeStuff::now();
        soldier->behavior = Enemy::Behavior::DYING;
    }

    if (soldier->behavior == Enemy::Behavior::DYING && timeStuff::getPassedTime(soldier->processTime) >= soldierDyingTime) {
        soldier->behavior = Enemy::Behavior::DEAD;
    }

    checkAndOpenDoor(soldier, level);

    switch (soldier->behavior) {
    case Enemy::Behavior::DUTY: dutyAction(soldier, level); break;
    case Enemy::Behavior::SEARCHING: searchAction(soldier, level); break;
    case Enemy::Behavior::ATTACKING: break;
    }
}

u0 updateSoldierAnim(Soldier* soldier, vladlib::Transform& playerTransform) {
    using namespace timeStuff;

    auto& e = soldier->viewEntity;
    u32 x = 0;

    switch (soldier->behavior) {
    case Enemy::Behavior::DYING: {
        f32 passedTime = getPassedTime(soldier->processTime);
        x = (u32(passedTime / (soldierDyingTime / 5)));
        x *= 64;
        break;
    }
    case Enemy::Behavior::DEAD:
        x = 5 * 64;
        break;
    case Enemy::Behavior::DUTY:
    case Enemy::Behavior::SEARCHING:
        f32 enemyR  = ((i32)soldier->transform.rotation.y % 360);

        glm::vec3 tempVec(playerTransform.position - e.transform.position);
        glm::vec2 enemyToPlayerVec(tempVec.x, tempVec.z);

        f32 dx =  sinf(glm::radians(enemyR));
        f32 dz = -cosf(glm::radians(enemyR));
        glm::vec2 enemyVector = glm::normalize(glm::vec2(dx, dz));
        glm::vec2 leftSideVec = rotateVec2(enemyVector, 90.f);
        glm::vec2 rightSideVec = rotateVec2(enemyVector, -90.f);

        f32 resultRotation = angleBetweenVectors(enemyVector, enemyToPlayerVec);
        if (angleBetweenVectors(rightSideVec, enemyToPlayerVec) > angleBetweenVectors(leftSideVec, enemyToPlayerVec)) {
            resultRotation += (180 - resultRotation) * 2;
        }

        f32 xf = (resultRotation + 22.5) / 45;
        x = ((u32)xf % 8) * 64;
    }

    e.transform = soldier->transform;
    e.transform.rotation = -playerTransform.rotation;

    u32 y = 0;

    f32 passedTime = getPassedTime(soldier->stepingTime);

    if (1 < u32(soldier->behavior)) {
        switch (soldier->movment) {
        case Enemy::Movement::ATTACKING:
            x = 0;
            y = 1;
            break;
        case Enemy::Movement::ROTATE:
        case Enemy::Movement::IDLE:
            y = 2;
            break;
        case Enemy::Movement::WALKING:
            y = 3;
            if (passedTime > 0.4f) {
                soldier->stepingTime = timeStuff::now();
                soldier->translateAnimNumber += 1;
                soldier->translateAnimNumber %= 4;
            }
            y += soldier->translateAnimNumber;
            break;
        case Enemy::Movement::RUNNING:
            y = 3;
            if (passedTime > 0.2f) {
                soldier->stepingTime = timeStuff::now();
                soldier->translateAnimNumber += 1;
                soldier->translateAnimNumber %= 4;
            }
            y += soldier->translateAnimNumber;
        break;
    }
    }

    y *= 64;
    e.material.uvCoordinates = {
        {x,      y     },
        {x,      y + 64},
        {x + 64, y + 64},
        {x + 64, y     },
    };
}

u0 initEnemies(std::vector<Soldier>* soldiers, const nlohmann::json& location) {
    enum SIDES : i32 { EAST = 90, WEST };

    const auto& enemies = location["enemies"];
    soldiers->reserve(enemies.size());

    for (const auto& enemy : enemies) {
        soldiers->push_back({});
        auto& soldier = soldiers->back();
        createSolider(&soldier, { enemy["x"], 0, enemy["y"] });
        soldier.viewEntity.material.image = &LoadedImages::Get().getLoadedImage("soldier");
        soldier.viewEntity.material.uvCoordinates.reserve(4);
    }
}
