#include "platform.h"
#include "raylib.h"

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