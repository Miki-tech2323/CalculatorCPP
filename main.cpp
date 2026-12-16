#include "raylib.h"
#include <string>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
using namespace std; 

int main()
{
    InitWindow(800, 600, "Kalkulator");
    SetTargetFPS(60);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 30);
 
    const char *labels[5][4] = {
        {"C",   "DEL", "%", "/"},
        {"7",   "8",   "9", "*"},
        {"4",   "5",   "6", "-"},
        {"1",   "2",   "3", "+"},
        {"+/-", "0",   ".", "="}
    };
 
    const float margin = 20;
    const float gap = 10;
    const float top = 160;   // miejsce powyzej zostaje na wyswietlacz
    const float width = (800 - 2 * margin - 3 * gap) / 4;
    const float height = (600 - top - margin - 4 * gap) / 5;
    string content = "";
 
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
 
        for (int row = 0; row < 5; row++)
        {
            for (int col = 0; col < 4; col++)
            {
                Rectangle bounds = {
                    margin + col * (width + gap),
                    top + row * (height + gap),
                    width,
                    height
                };
 
                if (GuiButton(bounds, labels[row][col]))
                {
                    // tutaj dodasz logike kalkulatora
                    TraceLog(LOG_INFO, "Kliknieto: %s", labels[row][col]);
                    string clickedKey = labels[row][col];
                    if(clickedKey == "DEL"){
                        if (!content.empty()) content.pop_back();
                    }
                    else if(clickedKey == "C"){
                        content.clear();
                    }
                    else{
                        content.append(clickedKey);
                        TraceLog(LOG_INFO, "Content: %s", content.c_str());
                }}
            }
        }
 
        EndDrawing();
    }
 
    CloseWindow();
    return 0;
}
 