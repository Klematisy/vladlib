#pragma once

#include <chrono>
#include <thread>

#include "DrawUtils/draw.h"
#include "DrawUtils/camera.h"
#include "DrawUtils/entity.h"
#include "DrawUtils/frame_buffer.h"
#include "GraphicsAPI/graphics_api_types.h"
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
    gapi::initGraphicsContext(4, 1);
    gapi::initGraphicsBackend();

    gapi::WindowPTR window = gapi::createWindow(600, 600, "TETRIZ");
    SceneRenderer sr;
    sr.Init(window);

    constexpr u32 FPS = 120;
    f32 spf = 0.f;
    Time fps_control_start = now();
    Time fps_encounter_start = now();
    u32 fps_count = 0;

    gapi::enableBlending();
    gapi::enableDepthTest();

    gapi::ImageInfo image1, image2;
    image1.Init("resources/images/beautiful_minimalistic_boy.png");
    image2.Init("resources/images/wonam.jpg");

    Entity e, screen, scr1;
    e.mesh = MeshFactory::Get().CreateMesh("dauq");
    e.material.colors = {{1.0f, 1.0f, 1.0f, 1.0f}};
    e.material.image = &image1;
    e.transform.scale = {1.0f, 1.0f, 1.0f};
    e.transform.position = {0.0f, 0.0f, 0.2f};

    screen.mesh = MeshFactory::Get().CreateMesh("dauq");
    screen.material.colors = {{1.0f, 0.0f, 1.0f, 1.0f}};
    screen.transform.scale = {1.0f, 1.0f, 1.0f};
    screen.transform.position = {0.0f, 0.0f, 0.1f};

    scr1.mesh = MeshFactory::Get().CreateMesh("dauq");
    scr1.material.colors = {{1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 0.0f, 1.0f}};
    scr1.transform.scale = {1.0f, 1.0f, 1.0f};
    scr1.transform.position = {0.0f, 0.0f, 0.1f};

    FrameBaker baker, baker1;
    baker.Init();
    sr.RegisterFrameBaker(baker);
    baker.image.Init(700, 700, 4);
    screen.material.image = &baker.image;

    baker1.Init();
    sr.RegisterFrameBaker(baker1);
    baker1.image.Init(700, 700, 4);
    scr1.material.image = &baker1.image;

    OrthographicCamera camera;
    camera.zFar = 1;
    camera.zNear = -1;
    camera.left = 0;
    camera.right = 1;
    camera.top = 0;
    camera.bottom = 1;

    sr.SetCamera(&camera);

    while (gameIsRunning && window->IsOpen()) {
        sr.StartDraw();

        sr.StartBake(baker);
        sr.DrawEntity(e);
        sr.EndBake();

        sr.StartBake(baker1);
        sr.DrawEntity(screen);
        sr.EndBake();

        sr.DrawEntity(scr1);

        sr.EndDraw();
    }
}
