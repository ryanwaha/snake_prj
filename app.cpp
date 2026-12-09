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
    const GameState& gs;
    int x, y;
    Color block_color[2] = {BLACK,GRAY};


    Canva(const GameState& gss, int mx, int my, int cszz):
        csz(cszz), gs(gss), x(mx), y(my){
        InitWindow(x * csz, y * csz, "Snake");
        SetTargetFPS(120);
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
        DrawRectangle(dx, dy, sz, sz, RED);
    }
};



    
int main(){
    GameConfig gc(10,10, 30);

    GameState game(gc.mapx, gc.mapy);

    float timer = 0.0f;
    float interval = 0.2f;
    int current_input;

    bool go = true;

    Canva cnv(game, gc.mapx, gc.mapy, gc.cell_sz);

    while (!WindowShouldClose() && go) {
        timer += GetFrameTime();
        int key = GetKeyPressed();

        if(key!=0) current_input = key;//get input per frame, erase it after update direction -> better input

        while (timer >= interval){
            timer -= interval;

            GameState::Snake::Turn turn = GameState::Snake::Turn::straight;
            if (current_input == KEY_A || current_input == KEY_LEFT){
                turn = GameState::Snake::Turn::left;
                current_input = 0;
            }
            if (current_input == KEY_D || current_input == KEY_RIGHT){
                turn = GameState::Snake::Turn::right;
                current_input = 0;
            }
            // todo: input buffer, otherwise will have to **HOLD THE INPUT** during the entire tick
            if (!game.update(turn)) go = false;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        cnv.draw();
        EndDrawing();
    }
    WaitTime(3.0);
    CloseWindow();
    return 0; 
}