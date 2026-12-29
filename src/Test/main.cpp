#if 1
#include "vladoom/vladoom.h"

int main() {
    vladoom();
}

#elif 1

#include "font_test.h"

int main() {
    tetriz();
}

#else

#include <thread>
#include <chrono>

#include "vladlib/DrawUtils/draw.h"
#include "vladlib/DrawUtils/entity.h"
#include "vladlib/GraphicsAPI/window.h"
#include "vladlib/GraphicsAPI/graphics_api.h"

auto& now = std::chrono::high_resolution_clock::now;
using Time = std::chrono::steady_clock::time_point;
using Duration = std::chrono::duration<float>;
float getPassedTime(const Time& tp) {
    Duration dur = now() - tp;
    return dur.count();
}

void CompareFrameBakerWithWindow(vladlib::FrameBaker& fm, const gapi::Window& w) {
    fm.image.Init(w.GetWidth(), w.GetHeight(), fm.image.r_BPP, Range());
}

#define ENUM_CLASS_GEN(ENUM_NAME, TYPE, ...) \
    enum class ENUM_NAME : TYPE {__VA_ARGS__};


int main() {
    gapi::initGraphicsContext(4, 1);
    gapi::initGraphicsBackend();

    gapi::WindowPTR window = gapi::createWindow(600, 600, "vlad");
    using namespace std::string_literals;
    using namespace vladlib;
    SceneRenderer sr;
    sr.Init(window);

    gapi::enableDepthTest();

    Shader myCustomShader;
    myCustomShader.Init();
    myCustomShader.AddSrcFile("resources/shaders/main.glsl", gapi::SHADER_TYPE::VERTEX | gapi::SHADER_TYPE::FRAGMENT);
    myCustomShader.Compile();

    Entity quad1;
    quad1.mesh = MeshFactory::Get().CreateMesh("quad");
    quad1.transform.deltaPivot = {0.5f, 0.5f, 0.5f};
    quad1.transform.position = {0.5f, 0.5f, 0.0f};
    quad1.transform.scale = {0.1f, 0.1f, 0.0f};
    quad1.material.shader = &myCustomShader;

    OrthographicCamera camera;
    camera.left = 0;
    camera.right = 1;
    camera.top = 0;
    camera.bottom = 1;

    sr.SetCamera(&camera);

    constexpr uint32_t FPS = 120;
    float spf = 0.f;
    Time fps_control_start = now();
    Time fps_encounter_start = now();
    uint32_t fps_count = 0;

    float phi = 0.f;
    float spd = 5.f;

    auto a = now();
    while (window->IsOpen()) {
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


        if (window->KeyIsPressed(gapi::KEY::ESCAPE)) {
            break;
        }

        if (window->KeyIsTapped(gapi::KEY::R)) {
            myCustomShader.HotReload();
        }

        if (window->KeyIsPressed(gapi::KEY::LEFT)) {
            phi -= spd * spf;
        }

        if (window->KeyIsPressed(gapi::KEY::RIGHT)) {
            phi += spd * spf;
        }

        sr.StartDraw();

        myCustomShader.GetShaderProgram()->SetFloat2("u_Resolution", {(f32)window->GetWidth(), (f32)window->GetHeight()});
        myCustomShader.GetShaderProgram()->SetFloat("u_Time", getPassedTime(a));
        sr.DrawEntity(quad1);
        quad1.transform.scale.x += 0.001f;
        quad1.transform.scale.y += 0.001f;

        sr.EndDraw();
    }

    return 0;
}

#endif
