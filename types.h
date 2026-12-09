#pragma once

struct Point{
    int x = 0;
    int y = 0;

    Point operator+(const Point &rhs){
        return {x+rhs.x,y+rhs.y};
    }
    Point operator==(const Point &rhs){
        return {x==rhs.x && y==rhs.y};
    }
};

enum class Dir{
    UP=0,
    RIGHT=1,
    DOWN=2,
    LEFT=3
};

Point getTurnPoint(Dir dir_){
    switch (dir_){
    case Dir::UP: return {-1,0};
    case Dir::DOWN: return {1,0};
    case Dir::RIGHT: return {0,1};
    case Dir::LEFT: return {0,-1};
    default: return {0,0};
    }
}