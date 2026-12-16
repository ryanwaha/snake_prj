#pragma once
#include<iostream>
#include<deque>
#include<vector>
#include <stdexcept>
#include <random>

#include "types.h"

#define FOOD 1
#define WALL 2

struct GameState{
    int w, h, tick, len, init_len;
    std::vector<int> map;
    Point headp;
    Dir dir;

    // (tail) <====- (head)
    GameState(int ww, int hh, std::vector<Point> init, Dir init_dir):
        w(ww), h(hh), map(ww * hh, 0), dir(init_dir){
            init_len = init.size();
            init_snake(init);
            len = init_len;
            tick = init_len; // start from tick one
            headp = init[len - 1];
            rand_place(FOOD);
            rand_place(WALL);
            rand_place(WALL);
            rand_place(WALL);
        }

    void init_snake(std::vector<Point> init){
        for (int i = 1; i <= init_len; i++){
            map[p2i(init[i - 1])] = (-1) * i;
        }
    }

    Point new_head(Dir d){
        Point delta;
        switch (d){
            case Dir::right: delta = {1, 0}; break;
            case Dir::down:  delta = {0, 1}; break;
            case Dir::left:  delta = {-1, 0}; break;
            case Dir::up:    delta = {0, -1}; break;
        }
    return headp + delta;
    }

    Dir turn(Dir d, Turn t){
        return static_cast<Dir>((static_cast<int>(d) + static_cast<int>(t) + 4) % 4);
    }
    bool is_snake(int index){
    // (-1)(len) <= x <= (-1)(len - tick + 1)
        return (map[index] >= (-1) * tick && map[index] <= (-1)*(tick - len + 1));
    }

    bool is_clear(int index){
        return (!is_snake(index) && map[index] != FOOD && map[index] != WALL);
    }    
    
    bool is_safe(int index){
        return (!is_snake(index) && map[index] != WALL);
    }

    bool poor(Point p){
        // point out of range
        return (p.x < 0 || p.x >= w || p.y < 0 || p.y >= h);
    }

    void rand_place(int v){
        std::vector<int> empty;
        for (int i = 0; i < w * h; i++)
            if (is_clear(i)) empty.push_back(i);
        static std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<int> dist(0, empty.size() - 1);
        map[empty[dist(rng)]] = v;        
    }

    int next(Turn t){
        tick++;
        bool ate = false;
        dir = turn(dir, t);
        Point new_headp = new_head(dir);
        if (poor(new_headp)) return 1;
        if (is_snake(p2i(new_headp))) return 2;
        switch (map[p2i(new_headp)]){
            case WALL: return 3;
            case FOOD: ate = true;
        }
        headp = new_headp;
        map[p2i(headp)] = (-1) * tick;
        if (ate){
            len++;
            rand_place(FOOD); 
        }
        return 0;
    }
Point tailp(){
    Point p = headp;
    int dx[] = {1, 0, -1, 0};
    int dy[] = {0, -1, 0, 1};
    bool moved = true;
    while (moved){
        moved = false;
        for (int i = 0; i < 4; i++){
            Point np = p + Point{dx[i], dy[i]};
            if (poor(np)) continue;
            if (!is_snake(p2i(np))) continue;
            if (map[p2i(np)] == map[p2i(p)] + 1){
                p = np;
                moved = true;
                break;
            }
        }
    }
    return p;
}
    int p2i(Point p){
        return p.y * w + p.x;
    }
    Point i2p(int index){
        int x, y;
        x = index % w;
        y = (index - x) / w;
        return Point{x, y};
    }
};