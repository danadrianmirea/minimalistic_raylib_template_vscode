#include <raylib.h>

// ── Constants ────────────────────────────────────────────────────────────────
static constexpr int   SCREEN_WIDTH  = 960;
static constexpr int   SCREEN_HEIGHT = 540;
static constexpr float CIRCLE_RADIUS = 40.0f;
static constexpr float MOVE_SPEED    = 300.0f;

// ── Main ─────────────────────────────────────────────────────────────────────
int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Raylib Minimalistic Template");
    SetTargetFPS(60);

    // Circle starts in the center of the screen
    Vector2 circlePos = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // Move the circle with WASD (arrow keys work too)
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    circlePos.y -= MOVE_SPEED * dt;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  circlePos.y += MOVE_SPEED * dt;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  circlePos.x -= MOVE_SPEED * dt;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) circlePos.x += MOVE_SPEED * dt;

        // Keep the circle inside the screen bounds
        float screenWidth  = (float)GetScreenWidth();
        float screenHeight = (float)GetScreenHeight();
        if (circlePos.x < CIRCLE_RADIUS)                  circlePos.x = CIRCLE_RADIUS;
        if (circlePos.x > screenWidth - CIRCLE_RADIUS)    circlePos.x = screenWidth - CIRCLE_RADIUS;
        if (circlePos.y < CIRCLE_RADIUS)                  circlePos.y = CIRCLE_RADIUS;
        if (circlePos.y > screenHeight - CIRCLE_RADIUS)   circlePos.y = screenHeight - CIRCLE_RADIUS;

        // Render
        BeginDrawing();
        ClearBackground(Color{ 15, 15, 25, 255 });
        DrawCircleV(circlePos, CIRCLE_RADIUS, BLUE);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
