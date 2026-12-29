#pragma once

#include <array>
#include <thread>

#include "vladlib/DrawUtils/glm/ext.hpp"
#include "vladlib/environment.h"
#include "vladlib/GraphicsAPI/common.h"
#include "vladlib/DrawUtils/entity.h"


namespace timeStuff {
    constexpr f32 FPS = 0.f;
    extern f32 spf;

    inline auto& now = std::chrono::high_resolution_clock::now;
    using Time = std::chrono::steady_clock::time_point;
    using Duration = std::chrono::duration<f32>;
    inline f32 getPassedTime(const Time& tp) {
        Duration dur = now() - tp;
        return dur.count();
    }
}

inline bool vec3Equal(const glm::vec3& v1, const glm::vec3& v2) {
    constexpr float eps = 1e-5f;
    return  fabsf(v1.x - v2.x) < eps &&
            fabsf(v1.y - v2.y) < eps &&
            fabsf(v1.z - v2.z) < eps;
}

class Polygon4 {
public:
    inline u0 Clear() {
        m_FilledCount = 0;
    }

    inline const glm::vec3& operator[](u32 i) const {
        assert(i < m_FilledCount);
        return m_Points[i];
    }

    inline u0 AddPoint(const glm::vec3& point) {
        if (m_FilledCount == 4) {
            for (uint8_t i = 0; i < 3; i++) {
                m_Points[i] = m_Points[i + 1];
            }
            m_Points[3] = point;
        } else {
            m_Points[m_FilledCount++] = point;
        }
    }

    inline bool operator==(const Polygon4& other) const {
        uint8_t collision = 0;

        for (uint8_t i = 0; i < 4; i++) {
            for (uint8_t j = 0; j < 4; j++) {
                if (vec3Equal(m_Points[i], other.m_Points[j])) {
                    collision++;
                    break;
                }
            }
        }

        return collision == 4;
    }
private:
    std::array<glm::vec3, 4> m_Points{};
    uint8_t m_FilledCount = 0;
};

struct Primitive {
    vladlib::Mesh mesh;
    vladlib::Transform transform;
};
