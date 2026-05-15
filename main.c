#include "stdio.h"
#include "math.h"
#include "raylib.h"

#define WIDTH 800
#define HEIGHT 600

#define LINE_LENGTH 150.0f
#define LINE_THICKNESS 20.0f

#define BRANCH_ANGLE 40*DEG2RAD

int counter = 0;

void draw_counter()
{
    DrawText(TextFormat("%i", counter), 20, 20, 32, RED);
}

void draw_branch(int x, int y, float length, float thickness, float angle)
{
    if (length <= 1)
    {
        return;
    }
    
    Vector2 v1 = { x, y };

    float x_end = x + sinf(angle) * length;
    float y_end = y - cosf(angle) * length;
    Vector2 v2 = { x_end, y_end };

    DrawLineEx(v1, v2, thickness, RAYWHITE);

    float new_length = length * 0.7f;
    float new_thickness = thickness * 0.7f;

    float new_left_angle = angle - BRANCH_ANGLE;
    float new_right_angle = angle + BRANCH_ANGLE;
    
    draw_branch(v2.x, v2.y, new_length, new_thickness, new_right_angle);
    draw_branch(v2.x, v2.y, new_length, new_thickness, new_left_angle);
}

int main()
{
    InitWindow(WIDTH, HEIGHT, "Fractal Tree");
    SetTargetFPS(1);

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(BLACK);
            draw_branch(WIDTH/2, HEIGHT - 20, LINE_LENGTH, LINE_THICKNESS, 0);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}