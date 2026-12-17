#include "raylib.h"
#include <string>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <sstream>

using namespace std; 

double calculate(string s) {
    stringstream ss(s);
    double total = 0, term, num;
    char op;

    ss >> term;
    while (ss >> op >> num) {
        if (op == '*')      term *= num;
        else if (op == '/') term /= num;
        else {
            total += term;
            term = (op == '+') ? num : -num;
        }
    }
    return total + term;
}

enum class Ekran { eqiasion, total };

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
    double total;
    Ekran screen;
 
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
                    
                    TraceLog(LOG_INFO, "Kliknieto: %s", labels[row][col]);
                    string clickedKey = labels[row][col];
                    if(clickedKey == "DEL"){
                        if (!content.empty()) content.pop_back();
                        TraceLog(LOG_INFO, "Content: %s", content.c_str());
                        screen = Ekran::eqiasion;

 
                    }
                    else if(clickedKey == "C"){
                        content.clear();
                        TraceLog(LOG_INFO, "Content: %s", content.c_str());
                        screen = Ekran::eqiasion;

                    }
                    else if(clickedKey == "="){
                        total = calculate(content);
                        TraceLog(LOG_INFO, "Content: %s", content.c_str());
                        screen = Ekran::total;
                    }
                    else{
                        content.append(clickedKey);
                        TraceLog(LOG_INFO, "Content: %s", content.c_str());
                        screen = Ekran::eqiasion;

                }}

                if(screen == Ekran::eqiasion){
                    GuiLabel(Rectangle{ 20, 20, 760, 120 }, content.c_str());
                    GuiSetStyle(DEFAULT, TEXT_SIZE, 50);
                    GuiSetStyle(STATUSBAR, TEXT_ALIGNMENT, TEXT_ALIGN_RIGHT);
                    GuiStatusBar(Rectangle{ 20, 20, 760, 120 }, content.c_str());
                    GuiSetStyle(DEFAULT, TEXT_SIZE, 30);  
                }
                else if(screen == Ekran::total){
                    GuiLabel(Rectangle{ 20, 20, 760, 120 }, to_string(total).c_str());
                    GuiSetStyle(DEFAULT, TEXT_SIZE, 50);
                    GuiSetStyle(STATUSBAR, TEXT_ALIGNMENT, TEXT_ALIGN_RIGHT);
                    GuiStatusBar(Rectangle{ 20, 20, 760, 120 }, to_string(total).c_str());
                    GuiSetStyle(DEFAULT, TEXT_SIZE, 30);  
                }

            }
        }
 
        EndDrawing();
    }
 
    CloseWindow();
    return 0;
}
 