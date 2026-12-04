#include "raylib.h"
#include "rlgl.h"
#include <math.h>

static float EaseInOutQuad(float t)
{
    if (t < 0.5f) return 2.0f * t * t;
    float u = -2.0f * t + 2.0f;
    return 1.0f - (u * u) / 2.0f;
}

int main(void)
{
    InitWindow(960, 640, "Tutorial 2 - Cinematica 3D (Lineal, Oscilatorio en Y, Orbital)");
    SetTargetFPS(60);

    Camera3D cam = { 0 };
    cam.position   = { 0.0f, 6.0f, 14.0f };
    cam.target     = { 0.0f, 1.5f, 0.0f };
    cam.up         = { 0.0f, 1.0f, 0.0f };
    cam.fovy       = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        float time = (float)GetTime();

        // Control de camara (camara.cpp)
        if (IsKeyDown(KEY_RIGHT)) cam.position.x += 0.15f;
        if (IsKeyDown(KEY_LEFT))  cam.position.x -= 0.15f;
        if (IsKeyDown(KEY_UP))    cam.target.y   += 0.15f;
        if (IsKeyDown(KEY_DOWN))  cam.target.y   -= 0.15f;
        if (IsKeyDown(KEY_Z))     cam.fovy       -= 0.8f;
        if (IsKeyDown(KEY_X))     cam.fovy       += 0.8f;
        if (IsKeyDown(KEY_A))     cam.up.x       -= 0.04f;
        if (IsKeyDown(KEY_D))     cam.up.x       += 0.04f;

        float durOrb = 4.0f;
        float faseOrb = fmodf(time, durOrb) / durOrb; // [0, 1)
        float anguloOrb = faseOrb * 2.0f * PI;
        float radioOrb = 2.5f;
        float orbX = 4.5f + cosf(anguloOrb) * radioOrb;
        float orbZ = sinf(anguloOrb) * radioOrb;
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);

        DrawGrid(16, 1.0f);

        rlPushMatrix();
        rlTranslatef(4.5f, 1.0f, 0.0f);
        DrawSphere({ 0, 0, 0 }, 0.8f, GOLD);
        rlPopMatrix();

        rlPushMatrix();
        rlTranslatef(orbX, 1.0f, orbZ);
        DrawSphere({ 0, 0, 0 }, 0.5f, BLUE);
        rlPopMatrix();

         EndMode3D();

        
        DrawText("Orbital (Azul)", 525, 520, 18, DARKBLUE);
        DrawText("Camara: Flechas (pos/target) | Z/X (fovy) | A/D (up.x)", 20, 15, 18, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}