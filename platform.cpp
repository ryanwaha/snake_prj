#pragma once
#include "raylib.h"
#include<string>
#include "core.cpp"

struct Canva{
    GameState& gs;
    GameConfig& gc;
    Color block_color[2] = {BLACK,BLACK};
    int x, y, csz;

    Canva(GameState& gss, GameConfig& gcc):
        gs(gss), gc(gcc){
            x = gc.mapx;
            y = gc.mapy;
            csz = gc.cell_sz;
            InitWindow(x * csz, y * csz, "Snake");
            SetTargetFPS(gc.fps);
        }

    void draw_home(){

    }
    void draw_game(){
        DrawRectangle(0, 0, x * csz, y * csz, BLACK);
    
        int sz = csz - 6;
        for (int i = 0; i < gs.map.size() ; i++){
            Color color = BLACK;
            if (gs.is_snake(i)) color = BLUE;
             switch (gs.map[i]){
                case (0): continue;
                case (FOOD): color = RED;      break; 
                case (WALL): color = YELLOW;   break;
             }
            Point p = gs.i2p(i);
            DrawRectangle(p.x * csz + 3, p.y * csz + 3, sz, sz, color);
        }
        Point head = gs.headp;
        DrawRectangle(head.x * csz + 3, head.y * csz + 3, sz, sz, GREEN);
    }
};

int get_KB_Input(){
    int last = 0;

    while(int key = GetKeyPressed()){
        if (key == KEY_A || key == KEY_LEFT){
            last = key;
        }else if (key == KEY_D || key == KEY_RIGHT){
            last = key;
        }
    }
    return last;
}
//UI
struct Button{
    Rectangle rect;
    const char* s;
    int fontSize;
    Color buttonColor,textColor;
    bool hovered = false;
    bool pressedHere = false;

    Button(int x, int y, int width = 200, int height = 100,
           Color buttonC = DARKGREEN, const char* s = "Default",
           int fontSize = 30, Color textC = GRAY)
        : rect{float(x), float(y), float(width), float(height)},
          s(s), fontSize(fontSize), buttonColor(buttonC), textColor(textC) {}

    bool update(Vector2 mousePoint, bool isPressed, bool isReleased) {
        hovered = CheckCollisionPointRec(mousePoint, rect);
        if (isPressed) pressedHere = hovered;

        if (isReleased) {
            bool clicked = pressedHere && hovered;
            pressedHere = false;
            return clicked;
        }
        return false;
    }

    void drawButton() const {
        Color fill = pressedHere && hovered ? GREEN : buttonColor;
        int textX = static_cast<int>(rect.x + (rect.width - MeasureText(s, fontSize)) / 2);
        int textY = static_cast<int>(rect.y + (rect.height - fontSize) / 2);
        DrawRectangleRounded(rect, 0.3f, 10, fill);
        DrawText(s, textX, textY, fontSize, textColor);
    }
};

class Platform {
    public:
        void drawMenu();
        void drawSettings(const GameConfig& config);
        void drawGame(const GameState& game);
        void drawPause();

    private:
        Button startBtn;
        Button settingsBtn;
        Button exitBtn;
};
