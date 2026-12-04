#include "raylib.h"
#include "bits/stdc++.h"

using namespace std;

struct Position{
    int x,y;
    Position(int rx,int ry) : x(rx),y(ry){};
};

struct GameConfig{//the setting of one game -> here is default
    int Cell_Size = 40;
    int row = 20;
    int col = 15;
    int begin_x = 5;
    int begin_y = 5;
    Color block_color[2] = {BLACK,GRAY};//可討論要不要給玩家修改cell_size

    //int seed = rand()
    GameConfig(int prow,int pcol/*....*/) : row(prow) ,col(pcol){};
    void Draw_Initial_Map(){
        int cnt = 0;
        for(int i=0;i<row;i++)
        for(int j=0;j<col;j++){
            int dx = begin_y + i*Cell_Size;
            int dy = begin_x + j*Cell_Size;
            DrawRectangle(dx,dy,Cell_Size,Cell_Size,block_color[cnt]);
            cnt = (cnt+1)%2;
        }
    }
    //遊戲繪圖以及其他功能可能可以放在game_state 要做討論
};

struct GameState{
    Position snake_head = {0,0};
    GameConfig conf;

    GameState(GameConfig rconf/**/) : conf(rconf){};

    // void import_config(GameConfig rconf){
    //     conf = rconf;
    //     return;
    // } maybe need change (?
    
    Position cal_snake_coor(){
        int cs = conf.Cell_Size;
        int dx = conf.begin_x + cs*snake_head.x + cs/2;
        int dy = conf.begin_x + cs*snake_head.y + cs/2;

        return {dx,dy};
    }

    void Draw_Snake(){
        Position cur = cal_snake_coor();
        DrawText("S",cur.x,cur.y,10,RAYWHITE);
        return;
    }

    void GetControll(){
        if(IsKeyDown(KEY_D)) snake_head.x += 1;
        else if(IsKeyDown(KEY_A)) snake_head.x -= 1;
        else if(IsKeyDown(KEY_W)) snake_head.y -= 1;
        else if(IsKeyDown(KEY_S)) snake_head.y += 1; //Hint:: 可做輸入優化
        return;
    }
};




int main() {
    InitWindow(1200, 700, "Movement");
    SetTargetFPS(120);

    GameConfig game(20,15);
    GameState gs(game);

    float timer = 0.0f;
    float interval = 0.1f;

    while (!WindowShouldClose()) {
        timer+=GetFrameTime();
        while(timer>=interval){
            timer-=interval;
            gs.GetControll();
            gs.cal_snake_coor();
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        game.Draw_Initial_Map();
        gs.Draw_Snake();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}