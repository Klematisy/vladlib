#pragma once

#include "vladlib/GraphicsAPI/common.h"
#include "vladlib/DrawUtils/entity.h"
#include "utils.h"
#include "nlohmann/json.hpp"

struct Creature {
    vladlib::Transform transform;
    i32 hitPoints = 100;
};

struct Enemy : public Creature {
    enum class Behavior : u32 {
        DYING = 0,
        DEAD = 1,
        DUTY = 2,
        SEARCHING = 3,
        ATTACKING = 4
    };
    enum class Movement : u32 {
        ATTACKING = 1,
        IDLE = 2,
        WALKING = 3,
        RUNNING = 4,
        ROTATE = 5
    };

    Behavior behavior;
    Movement movment;
    u32 translateAnimNumber = 0; // y
    u32 processAnimNumber = 0;   // x for processes
};

inline constexpr bool operator<(Enemy::Behavior& b1, Enemy::Behavior& b2) {
    return static_cast<u32>(b1) < static_cast<u32>(b2);
}

inline constexpr bool operator>(Enemy::Behavior& b1, Enemy::Behavior& b2) {
    return static_cast<u32>(b1) > static_cast<u32>(b2);
}

inline constexpr bool operator>=(Enemy::Behavior& b1, Enemy::Behavior& b2) {
    return static_cast<u32>(b1) >= static_cast<u32>(b2);
}

inline constexpr bool operator<=(Enemy::Behavior& b1, Enemy::Behavior& b2) {
    return static_cast<u32>(b1) <= static_cast<u32>(b2);
}

struct Soldier : public Enemy {
    timeStuff::Time stepingTime = timeStuff::now();
    timeStuff::Time processTime = timeStuff::now();

    vladlib::Entity viewEntity;
};

struct Level;

u0 updateSoldierData(Soldier* soldier, Level* level);
u0 updateSoldierAnim(Soldier* solider, vladlib::Transform& playerTransform);
u0 createSolider(Soldier* solider, const glm::vec3& position);
u0 update(Soldier* solider, vladlib::Transform& playerTransform);
u0 initEnemies(std::vector<Soldier>* soldiers, const nlohmann::json& location);
