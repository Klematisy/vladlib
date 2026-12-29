#pragma once

#include <chrono>
#include <thread>

#include "vladlib/DrawUtils/draw.h"
#include "vladlib/DrawUtils/camera.h"
#include "vladlib/DrawUtils/entity.h"
#include "vladlib/DrawUtils/frame_buffer.h"
#include "vladlib/DrawUtils/shader.h"
#include "vladlib/GraphicsAPI/graphics_api_types.h"
#include "vladlib/GraphicsAPI/window.h"
#include "vladlib/GraphicsAPI/graphics_api.h"
#include "vladlib/FontGenerator/font_generator.h"

using namespace vladlib;

static bool gameIsRunning = true;

static auto& now = std::chrono::high_resolution_clock::now;
using Time = std::chrono::steady_clock::time_point;
using Duration = std::chrono::duration<float>;
f32 getPassedTime(const Time& tp) {
    Duration dur = now() - tp;
    return dur.count();
}

#include <cstdio>

static u0 setupInscription(const std::string& text, Font& f, std::vector<Entity>& inscription) {
    const f32 size = 0.2f;
    const f32 baseline = 0.2f;
    f32 penX = 0.05f;

    inscription.clear();
    for (char c : text) {
        auto tile = f.GetGlyph(c, 30);

        if (c != ' ') {
            Entity e;
            e.mesh = MeshFactory::Get().CreateMesh("quad");

            e.transform.scale.x = f32(tile.glyph->planeBounds.r - tile.glyph->planeBounds.l) * size;
            e.transform.scale.y = f32(tile.glyph->planeBounds.t - tile.glyph->planeBounds.b) * size;

            e.transform.position.x = penX + f32(tile.glyph->planeBounds.l) * size;
            e.transform.position.y = baseline - f32(tile.glyph->planeBounds.t) * size;

            // printf("%f, %f, %f, %f\n", l, b, r, t);
            // printf("%f, %f, %f, %f\n", l, b, r, t);

            e.material.image = tile.tex;
            const f32 H = e.material.image->r_Height;
            e.material.uvCoordinates = {
                { f32(tile.glyph->atlasBounds.l), H - f32(tile.glyph->atlasBounds.b) },
                { f32(tile.glyph->atlasBounds.l), H - f32(tile.glyph->atlasBounds.t) },
                { f32(tile.glyph->atlasBounds.r), H - f32(tile.glyph->atlasBounds.t) },
                { f32(tile.glyph->atlasBounds.r), H - f32(tile.glyph->atlasBounds.b) },
            };
            inscription.push_back(e);

        }

        penX += f32(tile.glyph->advance) * size;
    }
}

u0 tetriz() {
    gapi::initGraphicsContext(4, 1);
    gapi::initGraphicsBackend();

    gapi::WindowPTR window = gapi::createWindow(600, 600, "TETRIZ");
    SceneRenderer sr;
    sr.Init(window);

    Shader sh;
    sh.Init();
    sh.AddSrcFile("resources/shaders/font.glsl");
    sh.Compile();

    std::vector<Entity> inscription;

    Font f("resources/fonts/Helvetica.ttf");
    setupInscription("Vladq", f, inscription);

    for (auto& e : inscription) {
        e.material.shader = &sh;
    }

    OrthographicCamera camera;
    camera.zFar = 1;
    camera.zNear = -1;
    camera.left = 0;
    camera.right = 1;
    camera.top = 0;
    camera.bottom = 1;

    sr.SetCamera(&camera);

    using namespace std::chrono_literals;

    auto now = std::chrono::steady_clock::now;
    using dur = std::chrono::duration<float>;

    auto s = now();

    while (gameIsRunning && window->IsOpen()) {
        std::this_thread::sleep_until(s);
        s += 1s;

        sr.StartDraw();
        for (auto& a : inscription)
            sr.DrawEntity(a);
        sr.EndDraw();
    }
}
