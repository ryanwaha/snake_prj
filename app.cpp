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
        for (const Point& p: gs.snake_.body_){
            int dx = p.x * csz + 3;
            int dy = p.y * csz + 3;
            
            DrawRectangle(dx, dy, sz, sz, BLUE);
        }
        int dx = gs.snake_.body_.back().x * csz + 3;
        int dy = gs.snake_.body_.back().y * csz + 3;
        DrawRectangle(dx, dy, sz, sz, GREEN);

        for (int i = 0; i < gs.map_.width; i++){
            for (int j = 0; j < gs.map_.height; j++){
                int dx = i * csz + 3;
                int dy = j * csz + 3;
                if (gs.map_.at(0, i, j)) DrawRectangle(dx, dy, sz, sz, RED);
                if (gs.map_.at(1, i, j)) DrawRectangle(dx, dy, sz, sz, YELLOW);
                // if (gs.map_.at(2, i, j)) DrawRectangle(dx, dy, sz, sz, PURPLE);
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
    GameState::Snake::Turn turn = GameState::Snake::Turn::straight;

    while (!WindowShouldClose()) {
        timer += GetFrameTime();
        int key = get_KB_Input();
        //========controller
        switch(key)
        {
        case KEY_A:
        case KEY_LEFT:
            turn = GameState::Snake::Turn::left;
            break;
        case KEY_D:
        case KEY_RIGHT:
            turn = GameState::Snake::Turn::right;
            break;
        }
        

        tps = IsKeyDown(KEY_SPACE) ? 10.0f : d_tps; 
        
        //========controller
        interval = 1.0f / tps;
        while (timer >= interval){
            timer -= interval;
          
            if (!game.update(turn)) goto exit; // quit instantly without drawing an extra frame
            turn = GameState::Snake::Turn::straight;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        cnv.draw();
        EndDrawing();
    }
    exit:
    WaitTime(1.0);
    CloseWindow();
    return 0; 
}