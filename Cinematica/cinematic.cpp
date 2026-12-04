// cinematic.cpp
// Compilar en Linux:
// g++ cinematic.cpp -o cinematic -I/usr/local/include -L/usr/local/lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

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

    // Parametros del movimiento oscilatorio en el eje Y
    float centroY     = 3.0f;  // Altura de equilibrio en Y
    float amplitudY   = 2.2f;  // A: Distancia maxima desde el centroY (-2.2 a +2.2)
    float frecuenciaY = 2.5f;  // w: Rapidez angular del vaiven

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

        // 1. CINEMATICA LINEAL (fmodf + ping-pong + easing)
        float durLin = 3.0f;
        float faseLin = fmodf(time, durLin) / durLin; // [0, 1)
        float pingPong = (faseLin < 0.5f) ? (faseLin * 2.0f) : (2.0f - faseLin * 2.0f);
        float posZLin = -3.0f + (3.0f - (-3.0f)) * EaseInOutQuad(pingPong);

        // 2. CINEMATICA OSCILATORIA EN EJE Y: y(t) = centroY + A * sin(w * t)
        float posYOsc = centroY + amplitudY * sinf(frecuenciaY * time);

        // 3. CINEMATICA ORBITAL (fmodf + coordenadas circulares)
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

        // Movimiento lineal (Cubo rojo)
        rlPushMatrix();
        rlTranslatef(-4.5f, 1.0f, posZLin);
        DrawCube({ 0, 0, 0 }, 1.6f, 1.6f, 1.6f, RED);
        DrawCubeWires({ 0, 0, 0 }, 1.6f, 1.6f, 1.6f, MAROON);
        rlPopMatrix();

        // Movimiento oscilatorio en eje Y (Cono purpura + guia vertical)
        DrawLine3D({ 0.0f, centroY - amplitudY, 0.0f }, { 0.0f, centroY + amplitudY, 0.0f }, GRAY);
        rlPushMatrix();
        rlTranslatef(0.0f, posYOsc, 0.0f);
        // radiusTop = 0.0f, radiusBottom = 1.0f -> cono con punta arriba y base abajo
        DrawCylinder({ 0, 0, 0 }, 0.0f, 1.0f, 1.8f, 20, PURPLE);
        DrawCylinderWires({ 0, 0, 0 }, 0.0f, 1.0f, 1.8f, 20, DARKPURPLE);
        rlPopMatrix();

        // Centro y satelite en movimiento orbital (Esferas amarilla y azul)
        rlPushMatrix();
        rlTranslatef(4.5f, 1.0f, 0.0f);
        DrawSphere({ 0, 0, 0 }, 0.8f, GOLD);
        rlPopMatrix();

        rlPushMatrix();
        rlTranslatef(orbX, 1.0f, orbZ);
        DrawSphere({ 0, 0, 0 }, 0.5f, BLUE);
        rlPopMatrix();

        EndMode3D();

        DrawText("Lineal (Rojo)", 45, 520, 18, MAROON);
        DrawText(TextFormat("Osc Y Cono (Purpura): %.2f", posYOsc), 225, 520, 18, DARKPURPLE);
        DrawText("Orbital (Azul)", 525, 520, 18, DARKBLUE);
        DrawText("Camara: Flechas (pos/target) | Z/X (fovy) | A/D (up.x)", 20, 15, 18, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}