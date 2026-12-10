#pragma once
#include "raylib.h"
#include<string>
#include<vector>
#include "core.cpp"

struct Canva{
    GameState& gs;
    GameConfig& gc;
    Color block_color[2] = {WHITE,GRAY};


    Canva(GameState& gss, GameConfig& gcc):
        gs(gss), gc(gcc){
        InitWindow(gc.mapx * gc.cell_sz, gc.mapy * gc.cell_sz, "Snake");
        SetTargetFPS(gc.fps);
    }

    void draw(){
        int cnt = 0;
        for (int i = 0; i < gc.mapx; i++){
            for (int j = 0; j <gc.mapy; j++){
                int dx = i * gc.cell_sz;
                int dy = j * gc.cell_sz;
                DrawRectangle(dx,dy,gc.cell_sz, gc.cell_sz, block_color[cnt]);
                cnt = (cnt + 1) % 2;
            }
            cnt = (cnt + 1) % 2;
    
        }
        int sz = gc.cell_sz - 6;
        for (const Point& p: gs.snake_.body_){
            int dx = p.x * gc.cell_sz + 3;
            int dy = p.y * gc.cell_sz + 3;
            
            DrawRectangle(dx, dy, sz, sz, BLUE);
        }
        int dx = gs.snake_.body_.back().x * gc.cell_sz + 3;
        int dy = gs.snake_.body_.back().y * gc.cell_sz + 3;
        DrawRectangle(dx, dy, sz, sz, GREEN);

        for (int i = 0; i < gs.map_.width; i++){
            for (int j = 0; j < gs.map_.height; j++){
                int dx = i * gc.cell_sz + 3;
                int dy = j * gc.cell_sz + 3;
                if (gs.map_.at(0, i, j)) DrawRectangle(dx, dy, sz, sz, RED);
                if (gs.map_.at(1, i, j)) DrawRectangle(dx, dy, sz, sz, YELLOW);
                // if (gs.map_.at(2, i, j)) DrawRectangle(dx, dy, sz, sz, PURPLE);
            }
        }
    }
};

int get_KB_Input(){
    int last = 0;

    while(int key = GetKeyPressed()){
        if (key == KEY_A || key == KEY_LEFT)
            last = key;

        else if (key == KEY_D || key == KEY_RIGHT)
            last = key;
    }

    return last;
}
//UI
struct Button{
    Rectangle rect;
    std::string s = "";

    int fontSize = 30;

    Color normalColor,textColor;
};

// class Platform {
//     public:
//         void drawMenu();
//         void drawSettings(const GameConfig& config);
//         void drawGame(const GameState& game);
//         void drawPause();

//     private:
//         Button startBtn;
//         Button settingsBtn;
//         Button exitBtn;
// };