#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main()
{
    InitWindow(800, 600, "raygui - controls test suite");
    SetTargetFPS(60);

    bool showMessageBox = false;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

        int GuiGrid(Rectangle{0, 200, 800, 400}, NULL, float spacing, int subdivs, Vector2 *mouseCell);

        if (GuiButton((Rectangle){ 24, 24, 120, 30 }, "#191#Show Message"))
            showMessageBox = true;

        

        EndDrawing();
    }

    CloseWindow();
    return 0;
}