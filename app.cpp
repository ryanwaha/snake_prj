#include "core.cpp"
#include "raylib.h"
#include "platform.cpp"

struct GameConfig{
    int mapx, mapy;
    int cell_sz;

    GameConfig(int mx, int my, int csz): mapx(mx), mapy(my), cell_sz(csz){}
};

struct Canva{
    int csz;
    GameState& gs;
    int x, y;
    Color block_color[2] = {WHITE,GRAY};


    Canva(GameState& gss, int mx, int my, int cszz, int fps):
        csz(cszz), gs(gss), x(mx), y(my){
        InitWindow(x * csz, y * csz, "Snake");
        SetTargetFPS(fps);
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
                if (gs.map_.at(0, i, j) == 1) {DrawRectangle(dx, dy, sz, sz, BLUE); continue;}  // body
                if (gs.map_.at(0, i, j) == 2) {DrawRectangle(dx, dy, sz, sz, GREEN); continue;} // head
                if (gs.map_.at(1, i, j))      {DrawRectangle(dx, dy, sz, sz, RED); continue;}        // food
                if (gs.map_.at(2, i, j))      {DrawRectangle(dx, dy, sz, sz, YELLOW); continue;}     // wall
            }
        }
    }
};



    
int main(){
    GameConfig gc(20,20, 30);

    GameState game(gc.mapx, gc.mapy);


    int fps = 120;
    float d_tps = 2.1f;
    float tps = d_tps;
    float interval = 1.0f / tps;
    float timer = 0.0f;

    Canva cnv(game, gc.mapx, gc.mapy, gc.cell_sz, fps);
    Turn turn = Turn::straight;

    while (!WindowShouldClose()) {
        timer += GetFrameTime();
        int key = get_KB_Input();
        //========controller
        switch(key)
        {
        case KEY_A:
        case KEY_LEFT:
            turn = Turn::left;
            break;
        case KEY_D:
        case KEY_RIGHT:
            turn = Turn::right;
            break;
        }
        

        tps = IsKeyDown(KEY_SPACE) ? 10.0f : d_tps; 
        
        //========controller
        interval = 1.0f / tps;
        while (timer >= interval){
            timer -= interval;
          
            game.next(turn);
            if (!game.good) goto end;
            turn = Turn::straight;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        cnv.draw();
        EndDrawing();
    }
    end:
    WaitTime(1.0);
    CloseWindow();
    return 0; 
}