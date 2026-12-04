#include "raylib.h"
#include "rlgl.h"
#include <math.h>

int main(void)
{
    InitWindow(960, 640, "Tutorial 1 - Transformaciones (Trasladar, Rotacion, Escalar)");
    SetTargetFPS(60);

    // Configuracion de camara
    Camera3D cam = { 0 };
    cam.position   = { 0.0f, 4.5f, 12.0f };
    cam.target     = { 0.0f, 0.0f, 0.0f };
    cam.up         = { 0.0f, 1.0f, 0.0f };
    cam.fovy       = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        float t = (float)GetTime();

        // Controles de camara
        if (IsKeyDown(KEY_RIGHT)) cam.position.x += 0.15f;
        if (IsKeyDown(KEY_LEFT))  cam.position.x -= 0.15f;
        if (IsKeyDown(KEY_UP))    cam.target.y   += 0.15f;
        if (IsKeyDown(KEY_DOWN))  cam.target.y   -= 0.15f;
        if (IsKeyDown(KEY_Z))     cam.fovy       -= 0.8f;
        if (IsKeyDown(KEY_X))     cam.fovy       += 0.8f;
        if (IsKeyDown(KEY_A))     cam.up.x       -= 0.04f;
        if (IsKeyDown(KEY_D))     cam.up.x       += 0.04f;

        float posX = -4.5f + sinf(t * 5.0f) * 1.2f;
        float posY =  1.0f + cosf(t * 5.0f) * 0.6f;

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);

        DrawGrid(16, 1.0f);

        rlPushMatrix();
        rlTranslatef(-5, posY , 0.0f);
        DrawSphere({ 0, 0, 0 }, 1.1f, RED);
        DrawSphereWires({ 0, 0, 0 }, 1.1f, 14, 14, MAROON);
        rlPopMatrix();

        EndMode3D();

        DrawText("trasladar - Esfera (Rojo)", 40, 520, 18, MAROON);
        DrawText("camara: Flechas (pos/target) | Z/X (fovy) | A/D (up.x)", 20, 15, 18, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}