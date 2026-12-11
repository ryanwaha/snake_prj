#pragma once
#include "raylib.h"
#include<string>
#include "core.cpp"

struct Canva{
    GameState& gs;
    GameConfig& gc;
    Color block_color[2] = {WHITE,GRAY};
    int x, y, csz;

    Canva(GameState& gss, GameConfig& gcc):
        gs(gss), gc(gcc){
            x = gc.mapx;
            y = gc.mapy;
            csz = gc.cell_sz;
            InitWindow(x * csz, y * csz, "Snake");
            SetTargetFPS(gc.fps);
        }
    void draw(){
        int cnt = 0;
        for (int i = 0; i < x; i++){
            for (int j = 0; j < y; j++){
                int dx = i * csz;
                int dy = j * csz;
                DrawRectangle(dx,dy,csz, csz, block_color[cnt]);
                cnt = (cnt + 1) % 2;
            }
            cnt = (cnt + 1) % 2;
        }
        int sz = csz - 6;
        for (int i = 0; i < gs.map_.width; i++){
            for (int j = 0; j < gs.map_.height; j++){
                int dx = i * csz + 3;
                int dy = j * csz + 3;
                if (gs.map_.at(0, i, j) == 1) {DrawRectangle(dx, dy, sz, sz, BLUE);   continue;}    // body
                if (gs.map_.at(0, i, j) == 2) {DrawRectangle(dx, dy, sz, sz, GREEN);  continue;}    // head
                if (gs.map_.at(1, i, j))      {DrawRectangle(dx, dy, sz, sz, RED);    continue;}    // food
                if (gs.map_.at(2, i, j))      {DrawRectangle(dx, dy, sz, sz, YELLOW); continue;}    // wall
            }
        }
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