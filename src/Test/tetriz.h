#pragma once

#include <chrono>
#include <thread>

#include "DrawUtils/draw.h"
#include "Geometry/camera.h"
#include "Geometry/mesh.h"
#include "GraphicsAPI/window.h"
#include "GraphicsAPI/graphics_api.h"
#include "FontGenerator/font_generator.h"

using namespace vladlib;

static bool gameIsRunning = true;

static auto& now = std::chrono::high_resolution_clock::now;
using Time = std::chrono::steady_clock::time_point;
using Duration = std::chrono::duration<float>;
f32 getPassedTime(const Time& tp) {
    Duration dur = now() - tp;
    return dur.count();
}

u0 tetriz() {
    GAPI::initGraphicsContext(4, 1);
    GAPI::initGraphicsBackend();

    GAPI::WindowPTR window = GAPI::createWindow(600, 600, "TETRIZ");
    SceneRenderer sr;
    sr.Init(window);

    constexpr u32 FPS = 120;
    f32 spf = 0.f;
    Time fps_control_start = now();
    Time fps_encounter_start = now();
    u32 fps_count = 0;

    Font f("resources/fonts/undertale.ttf");
    CharTileInfo tileInfo = f.GetGlyph('u', 100);

    Shader shader;
    shader.Init();
    shader.AddSrcFile("resources/shaders/font.glsl", GAPI::SHADER_TYPE::VERTEX | GAPI::SHADER_TYPE::FRAGMENT);
    shader.Compile();

    Geom::Entity e;
    e.mesh = Geom::MeshFactory::Get().CreateMesh("quad");
    e.material.shader = &shader;
    e.material.image = tileInfo.tex;

    auto rect = tileInfo.glyph->getBoxRect();
    rect.y = tileInfo.tex->r_Height - rect.y - rect.h;

    LOGINF("x: " + TO_STR(rect.x) +
          " y: " + TO_STR(rect.y) +
          " w: " + TO_STR(rect.w) +
          " h: " + TO_STR(rect.h)
    );

    OrthographicCamera camera;
    camera.zFar = 1;
    camera.zNear = -1;
    camera.left = 0;
    camera.right = 1;
    camera.top = 1;
    camera.bottom = 0;

    sr.SetCamera(&camera);

    while (gameIsRunning && window->IsOpen()) {
        float passedTime = getPassedTime(fps_control_start);
        Duration sleepTime = Duration(1.f / FPS - passedTime) - std::chrono::milliseconds(1);
        if (sleepTime.count() > 0.f) {
            std::this_thread::sleep_for(sleepTime);
        }

        passedTime = getPassedTime(fps_control_start);
        while (getPassedTime(fps_control_start) < 1.f / FPS)
        {
            std::this_thread::yield();
        }
        fps_control_start = now();

        fps_count++;
        if (getPassedTime(fps_encounter_start) > 1.f) {
            fps_encounter_start = now();
            spf = 1.f / (float)fps_count;
            fps_count = 0;
        }

        if (window->KeyIsPressed(GAPI::KEY::ESCAPE)) {
            gameIsRunning = false;
        }

        if (window->KeyIsTapped(GAPI::KEY::R)) {
            shader.HotReload();
        }

        if (window->KeyIsTapped(GAPI::KEY::E)) {
            if (e.material.uvCoordinates.empty()) {
                e.material.uvCoordinates = {
                    {rect.x,          rect.y         },
                    {rect.x,          rect.y + rect.h},
                    {rect.x + rect.w, rect.y + rect.h},
                    {rect.x + rect.w, rect.y         },
                };
            } else {
                e.material.uvCoordinates.resize(0);
            }
        }

        sr.StartDraw();
        sr.DrawEntity(e);
        sr.EndDraw();
    }
}
