#include "core.cpp"
#include "raylib.h"
#include "platform.cpp"
#include "types.h"

using GSS = GameState::Snake;
    
int main(){
    GameConfig gc(20,20, 30,120);

    GameState game(gc.mapx, gc.mapy);


    int fps = 120;
    float d_tps = 2.1f;
    float tps = d_tps;
    float interval = 1.0f / tps;
    float timer = 0.0f;

    Canva cnv(game, gc);
    GSS::Turn turn = GSS::Turn::straight;

    while (!WindowShouldClose()) {
        timer += GetFrameTime();
        int key = get_KB_Input();
        //========controller
        switch(key)
        {
        case KEY_A:
        case KEY_LEFT:
            turn = GSS::Turn::left;
            break;
        case KEY_D:
        case KEY_RIGHT:
            turn = GSS::Turn::right;
            break;
        }
        

        tps = IsKeyDown(KEY_SPACE) ? 10.0f : d_tps; 
        
        //========controller
        interval = 1.0f / tps;
        while (timer >= interval){
            timer -= interval;
          
            if (!game.update(turn)) goto exit; // quit instantly without drawing an extra frame
            turn = GSS::Turn::straight;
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