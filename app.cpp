#include "core.cpp"
#include "raylib.h"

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
    float interval = 1.0f;

    Canva cnv(game, gc.mapx, gc.mapy, gc.cell_sz);

    while (!WindowShouldClose()) {
        timer += GetFrameTime();
        while (timer >= interval){
            timer -= interval;

            GameState::Snake::Turn turn = GameState::Snake::Turn::straight;
            if (IsKeyDown(KEY_LEFT)) turn = GameState::Snake::Turn::left;
            if (IsKeyDown(KEY_RIGHT)) turn = GameState::Snake::Turn::right; 
            // todo: input buffer, otherwise will have to **HOLD THE INPUT** during the entire tick
            game.snake_.move(turn);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        cnv.draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}