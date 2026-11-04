#include <fstream>
#include <thread>

#include "GraphicsAPI/common.h"
#include "Test/vladoom/level_construct.h"
#include "vladoom_common.h"
#include "nlohmann/json.hpp"

#include "hud.h"

#define COLLISIONS 1

VLADLIB_NAMESPACE_USING;
using namespace nlohmann;

namespace timeStuff {
    f32 fps = 1000000.f;
    f32 spf = 1 / fps;
}

u0 init(Game* game) {
    gapi::initGraphicsContext(4, 1);
    gapi::initGraphicsBackend();

    initMeshes();
    LoadTextures();

    game->stuff.window = gapi::createWindow(640, 480, "vladlib");

    game->stuff.renderer.Init(game->stuff.window);

    gapi::enableBlending();
    gapi::blendFunc(gapi::BLEND_PARAM::SRC_ALPHA, gapi::BLEND_PARAM::ONE_MINUS_SRC_ALPHA);
    gapi::enableDepthTest();

    auto& face = game->interface.hud.face.playerFace;
    auto& nums = game->interface.hud.hpCount;

    game->interface.gameplay.Init();
    game->interface.result.Init();

    game->stuff.renderer.RegisterFrameBaker(game->interface.gameplay.baker);
    game->stuff.renderer.RegisterFrameBaker(game->interface.result.baker);

    auto meshFactory = MeshFactory::Get();
    auto& gameplay = game->interface.gameplay.screenEntity;
    gameplay.mesh = meshFactory.CreateMesh("dauq");
    gameplay.transform.scale = {0.95f, 0.78f, 1.0f};
    gameplay.transform.position = {
        (1.f - gameplay.transform.scale.x) / 2,
        0.03f,
        0.1f
    };

    auto& resultScreen = game->interface.result.screenEntity;
    resultScreen.mesh = meshFactory.CreateMesh("dauq");
    resultScreen.transform.position.z = 0.0f;

    auto& background = game->interface.blueBackground;
    background.mesh = meshFactory.CreateMesh("dauq");
    background.transform.position.z = 0.0f;
    background.material.colors = {
        {0.f, 64.f / 255, 64.f / 255, 1.f},
        {0.f, 64.f / 255, 64.f / 255, 1.f},
        {0.f, 64.f / 255, 64.f / 255, 1.f},
        {0.f, 64.f / 255, 64.f / 255, 1.f},
    };

    auto& hud = game->interface.hud;
    auto& hudBack = hud.hudBackground;
    hudBack.mesh = meshFactory.CreateMesh("dauq");
    constexpr float HUD_SCALE = 3.f;
    auto& hScale = hudBack.transform.scale;
    auto& hPos = hudBack.transform.position;
    hScale = {0.335f * HUD_SCALE, 0.055f * HUD_SCALE, 0.0f};
    hPos = {0.0f, 1.f - hudBack.transform.scale.y - 0.01f, 0.2f};
    hudBack.material.image = &LoadedImages::Get().getTileNum("hud");
    hudBack.material.uvCoordinates = {
        {1,    1},
        {320,  1},
        {320, 40},
        {1,   40},
    };

    face.mesh = meshFactory.CreateMesh("dauq");
    face.transform.scale = {
        hScale.x * 24.f / 320.f,
        hScale.y * 31.5f / 40.f,
        0.0f
    };
    face.transform.position = {
        hScale.x * (137.f / 320.f),
        hPos.y + hScale.y * (5.f / 40.f),
        0.3f
    };
    face.material.image = &LoadedImages::Get().getTileNum("hud");


    textToGlyphMeshes<3>(nums);
    nums.transform.scale = {hScale.x * 24.f/320, hScale.y * 16.f/40, 1.f};
    nums.transform.position = {169.f/320 * hScale.x, hPos.y + 17.f/40.f * hScale.y, 0.3f};
    nums.material.image = &LoadedImages::Get().getTileNum("hud");

    hud.livesCount.mesh = meshFactory.CreateMesh("dauq");
    hud.livesCount.material.image = &LoadedImages::Get().getTileNum("hud");
    hud.livesCount.transform.scale = {hScale.x * 8.f/320, hScale.y * 16.f/40, 1.f};
    hud.livesCount.transform.position = {113.f/320 * hScale.x, hPos.y + 17.f/40.f * hScale.y, 0.3f};

    textToGlyphMeshes<2>(hud.bulletCount);
    hud.bulletCount.material.image = &LoadedImages::Get().getTileNum("hud");
    hud.bulletCount.transform.scale = {hScale.x * 16/320, hScale.y * 16.f/40, 1.f};
    hud.bulletCount.transform.position = {216.f/320 * hScale.x, hPos.y + 17.f/40.f * hScale.y, 0.3f};

    textToGlyphMeshes<6>(hud.scoreCount);
    hud.scoreCount.material.image = &LoadedImages::Get().getTileNum("hud");
    hud.scoreCount.transform.scale = {hScale.x * 48.f/320, hScale.y * 16.f/40, 1.f};
    hud.scoreCount.transform.position = {49.f/320 * hScale.x, hPos.y + 17.f/40.f * hScale.y, 0.3f};

    hud.gun.mesh = meshFactory.CreateMesh("dauq");
    hud.gun.transform.scale = {0.6f, 0.72f, 1.0f};
    hud.gun.transform.position = {
        (1.f - hud.gun.transform.scale.x) / 2,
        0.09f,
        0.2f
    };

    hud.gun.material.image = &LoadedImages::Get().getTileNum("guns");
    hud.gun.material.uvCoordinates = {
        {GUNS.x,              GUNS.y              },
        {GUNS.x + GUNS.width, GUNS.y              },
        {GUNS.x + GUNS.width, GUNS.y + GUNS.height},
        {GUNS.x,              GUNS.y + GUNS.height},
    };

    hud.gunTypeTable.mesh = meshFactory.CreateMesh("dauq");
    hud.gunTypeTable.transform.scale = {hScale.x * GUNS_TABLE.width / 320.f, hScale.y * GUNS_TABLE.height / 40.f, 1.0f};
    hud.gunTypeTable.transform.position = {hScale.x * 256/320.f, hPos.y + hScale.y * 9 / 40.f, 0.3f};
    hud.gunTypeTable.material.image = &LoadedImages::Get().getTileNum("hud");

    auto& player = game->player;
    player.position = {-34.5f, 0, 2};
    player.rotation = {0, 180, 0};
    player.inventory[0] = {.damage = 2};
    player.inventory[1] = {.damage = 3};
    player.inventory[2] = {.damage = 4};
    player.inventory[3] = {.damage = 2};

    game->stuff.perspectiveCam.zFar = 1000.0f;
    game->stuff.perspectiveCam.zNear = 0.001f;
    game->stuff.perspectiveCam.aspectRatio = 5.5f / 3;
    game->stuff.perspectiveCam.fov = 60.0f;

    game->stuff.orthographicCam.zFar = 1;
    game->stuff.orthographicCam.zNear = -1;
    game->stuff.orthographicCam.left = 0;
    game->stuff.orthographicCam.right = 1;
    game->stuff.orthographicCam.top = 0;
    game->stuff.orthographicCam.bottom = 1;
}

u0 Update(Game* game) {
    auto collides = [&](i32 x, i32 z) {
    #if COLLISIONS == 0
        return true;
    #endif
        const auto& level = game->level;
        x = (x < 0) ? -x : x;
        if (0 <= x && x < level.mapW && 0 <= z && z < level.mapH) {
            return level.collisionsField[z * level.mapW + x] == 0 && x >= 0 && z >= 0;
        }

        return true;
    };

    compareFrameBakerWithWindow(game->interface.gameplay, *game->stuff.window);
    compareFrameBakerWithWindow(game->interface.result, *game->stuff.window);

    updateHudData(game->interface.hud, game->player);

    glm::vec3& player_r = game->player.rotation;
    glm::vec3& player_p = game->player.position;

    float spd = 4.f * timeStuff::spf;
    float colSpd = spd / 7.5f / timeStuff::spf;
    float rot_spd = 110.0f * timeStuff::spf;

    if (game->stuff.window->KeyIsPressed(gapi::KEY::X)) {
        float dx =  sinf(glm::radians(player_r.y)) * (colSpd * 1.8f);
        float dz = -cosf(glm::radians(player_r.y)) * (colSpd * 1.8f);

        float x = player_p.x + dx;
        float z = player_p.z + dz;

        for (auto& door : game->level.doors) {
            const auto& pos = door.r_DoorEntity.transform.position;
            if (fabsf(x - pos.x) < 0.4f && fabsf(z - pos.z) < 0.4f) {
                door.Open();
            }
        }
    }

    for (auto& door : game->level.doors) {
        door.Update(player_p);
    }

    bool isShooting = false;
    if (game->stuff.window->KeyIsPressed(gapi::KEY::Z)) {
        isShooting = true;
    }
    gunShootEvent(game->player, game->interface.hud.gun, isShooting);

    if (game->stuff.window->KeyIsTapped(gapi::KEY::SPACE) && game->player.inventory[(u8)game->player.pickedGun]->currentAnimFrame == 0) {
        do {
            game->player.pickedGun++;
            game->player.pickedGun %= 4;
        } while (!game->player.inventory[(u8)game->player.pickedGun]);
        Rectanglei uv = GUNS;
        uv.y = GUNS.y + (i32)game->player.pickedGun * GUNS.height;
        game->interface.hud.gun.material.uvCoordinates = {
            {uv.x,            uv.y            },
            {uv.x + uv.width, uv.y            },
            {uv.x + uv.width, uv.y + uv.height},
            {uv.x,            uv.y + uv.height},
        };
    }

    float dx = 0.0f;
    float dz = 0.0f;

    if (game->stuff.window->KeyIsPressed(gapi::KEY::UP)) {
        dx =  sinf(glm::radians(player_r.y));
        dz = -cosf(glm::radians(player_r.y));
    }
    if (game->stuff.window->KeyIsPressed(gapi::KEY::DOWN)) {
        dx = -sinf(glm::radians(player_r.y));
        dz =  cosf(glm::radians(player_r.y));
    }

    if (game->stuff.window->KeyIsPressed(gapi::KEY::RIGHT))
        player_r.y += rot_spd;
    else if (game->stuff.window->KeyIsPressed(gapi::KEY::LEFT))
        player_r.y -= rot_spd;

    if (game->stuff.window->KeyIsPressed(gapi::KEY::ESCAPE)) {
        game->isRunning = false;
    }

    if (collides((int)(player_p.x + dx * colSpd), (int) player_p.z))
        player_p.x += dx * spd;

    if (collides((int)player_p.x, (int) (player_p.z + dz * colSpd)))
        player_p.z += dz * spd;

    game->stuff.perspectiveCam.transform.position = player_p;
    game->stuff.perspectiveCam.transform.rotation = player_r;
}

u0 DrawEntities(Game* game) {
    auto& sr = game->stuff.renderer;

    game->stuff.window->SetViewport({0, 0, game->stuff.window->GetWidth(), game->stuff.window->GetHeight()});

    auto& perspectiveCam = game->stuff.perspectiveCam;
    auto& orthographicCam = game->stuff.orthographicCam;

    sr.StartDraw();
    sr.SetCamera(&perspectiveCam);

    sr.StartBake(game->interface.gameplay.baker);
    sr.DrawEntity(game->level.location);
    for (auto& e : game->level.doors)
        sr.DrawEntity(e.r_DoorEntity);
    sr.EndBake();

    sr.SetCamera(&orthographicCam);

    sr.StartBake(game->interface.result.baker);
        sr.DrawEntity(game->interface.gameplay.screenEntity);
        sr.DrawEntity(game->interface.blueBackground);
        sr.DrawEntity(game->interface.hud.face.playerFace);
        sr.DrawEntity(game->interface.hud.hudBackground);
        sr.DrawEntity(game->interface.hud.hpCount);
        sr.DrawEntity(game->interface.hud.livesCount);
        sr.DrawEntity(game->interface.hud.scoreCount);
        sr.DrawEntity(game->interface.hud.gun);
        sr.DrawEntity(game->interface.hud.gunTypeTable);
        sr.DrawEntity(game->interface.hud.bulletCount);
    sr.EndBake();

    float windowW = game->stuff.window->GetWidth();
    float windowH = game->stuff.window->GetHeight();

    constexpr float resAspectRatioW = 4.f;
    constexpr float resAspectRatioH = 3.f;

    float windowAR = windowW / windowH;

    int resWindowW = (int)windowW;
    int resWindowH = (int)windowH;

    if ((resAspectRatioW / resAspectRatioH) < windowAR) {
        resWindowW -= windowW - resAspectRatioW * windowH / resAspectRatioH;
    } else {
        resWindowH -= windowH - resAspectRatioH * windowW / resAspectRatioW;
    }

    game->stuff.window->SetViewport({(int)((windowW - resWindowW) / 2), (int)((windowH - resWindowH) / 2), resWindowW, resWindowH});

    sr.DrawEntity(game->interface.result.screenEntity);
    sr.EndDraw();
}


u0 vladoom() {
    using namespace timeStuff;

    Game game;
    init(&game);

    json firstLevel = json::parse(std::ifstream("src/Test/vladoom/LEVEL_ONE.JSON"));
    initLevel(&game.level, firstLevel);

    Time fps_control_start = now();
    Time fps_encounter_start = now();
    u32 fps_count = 0;

    Duration frame_update_renderer_time;
    std::vector<float> allValues;
    allValues.reserve(1000);
    constexpr i32 FPS = 0;
    // s_window->VSync(!FPS);

    while (game.stuff.window->IsOpen() && game.isRunning) {
        Time frame_start = now();
        if (FPS > 0) {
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
        }

        fps_count++;
        if (getPassedTime(fps_encounter_start) > 1.f) {
            fps_encounter_start = now();
            timeStuff::spf = 1.f / (float)fps_count;
            fps_count = 0;
            LOGINF("Frame time: " + TO_STR(frame_update_renderer_time.count()));
            allValues.push_back(frame_update_renderer_time.count());
            frame_update_renderer_time = {};
        }


        Update(&game);
        DrawEntities(&game);

        Time frame_end = now();
        if (frame_update_renderer_time.count() <= 0) {
            frame_update_renderer_time = frame_end - frame_start;
            continue;
        }

        if ((frame_end - frame_start).count() < frame_update_renderer_time.count()) {
            frame_update_renderer_time = frame_end - frame_start;
        }
    }

    float mid = 0.0f;
    for (float i : allValues) {
        mid += i;
    }
    LOGINF("Middle of all times: " + TO_STR(mid / allValues.size()));
}
