#include "raylib.h"
#include <string>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include <cmath>
#include <cstdlib>

using namespace std; 

double liczba(const char *&p) {
    char *end;
    double v = strtod(p, &end);
    p = end;
    return v;
}

double iloczyn(const char *&p) {
    double v = liczba(p);
    while (*p == '*' || *p == '/' || *p == '%') {
        char op = *p++;
        double r = liczba(p);
        v = op == '*' ? v * r : op == '/' ? v / r : fmod(v, r);
    }
    return v;
}

double oblicz(const string &s) {
    const char *p = s.c_str();
    double v = iloczyn(p);
    while (*p == '+' || *p == '-') {
        char op = *p++;
        double r = iloczyn(p);
        v = op == '+' ? v + r : v - r;
    }
    return v;
}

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
                    else if(clickedKey == "="){
                        content = oblicz(content);
                    }
                    else{
                        content.append(clickedKey);
                        TraceLog(LOG_INFO, "Content: %s", content.c_str());   
                }}

                    GuiLabel(Rectangle{ 20, 20, 760, 120 }, content.c_str());
                    GuiSetStyle(DEFAULT, TEXT_SIZE, 50);
                    GuiSetStyle(STATUSBAR, TEXT_ALIGNMENT, TEXT_ALIGN_RIGHT);
                    GuiStatusBar(Rectangle{ 20, 20, 760, 120 }, content.c_str());
                    GuiSetStyle(DEFAULT, TEXT_SIZE, 30);  
            }
        }
 
        EndDrawing();
    }
 
    CloseWindow();
    return 0;
}
 