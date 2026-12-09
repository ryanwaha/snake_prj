#include<iostream>
#include<deque>
#include<vector>
#include <stdexcept>

struct Point{
    int x = 0;
    int y = 0;
};

Point operator+(Point a, Point b) { return {a.x + b.x, a.y + b.y}; }
bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }

class GameState{
public:

    class Snake{
    public:
        enum class Dir{right, down, left, up};
        enum class Turn{left = -1, straight = 0, right = 1};
        Dir dir_;
        std::deque<Point> body_;   // front = tail, back = head


        Snake(Dir d, std::deque<Point> body) : dir_(d), body_(std::move(body)) {
            if (body_.size() < 2)
                throw std::invalid_argument("snake needs at least 2 segments");
        }

        // (tail) -=======> (head)
        void move(Turn t, bool grow = false){
            
            dir_ = turned(dir_, t);
            Point new_head = body_.back() + delta(dir_);      
            body_.push_back(new_head);
            if (!grow) body_.pop_front();  
        }

    private:
        Dir turned(Dir d, Turn t){
            return static_cast<Dir>((static_cast<int>(d) + static_cast<int>(t) + 4) % 4);
        }

        Point delta(Dir d){
            switch (d){
                case Dir::right: return {1, 0};
                case Dir::down: return {0, 1};
                case Dir::left: return {-1, 0};
                case Dir::up: return {0, -1};
            }
            return {0, 0};
        }
    };
    
    struct Map {
        int width, height;
        std::vector<std::vector<int>> layers;   // layers[layer][y * width + x]
    
        Map(int w, int h, int layerCount): 
            width(w), height(h), 
            layers(layerCount, std::vector<int>(w * h, 0)) {}
    
        int& at(int layer, int x, int y) {
            return layers[layer][y * width + x];
        }
    };

    Map map_;
    Snake snake_;
    GameState(int width, int height):
        map_(width, height, 1), snake_(Snake::Dir::right, {{1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {5, 2}, {5, 3}, {5, 4}}){}
    
    bool update(Snake::Turn t){
        snake_.move(t);
        if (!good_move()) return false;

        return true;
    }

private:
    bool in_range(Point p){
        return (p.x > 0 && p.x < map_.width && p.y > 0 && p.y < map_.height);
    }

    bool collided(Point p){
        return false;
    }

    bool good_move(){
        Point head = snake_.body_.back();

        if (!in_range(head)) return false;
        int temp = 0;
        for (const Point& p: snake_.body_)
            if (head == p) temp++;
        if (temp > 1) return false; // head itself will be counted
        if (collided(head)) return false;

        return true;
    }


    
 
    // keep for minimal viable back up  
    //void draw(){
    //   int w = map_.width;
    //   int h = map_.height; 
    //   std::vector<std::vector<char>> buff;
    //   for (int j = 0; j < h; j++) std::cout << "#";
    //   std::cout << "\n";
    //   for (int i = 0; i < w; i++){
    //        std::cout << "#";   
    //       for (int j = 0; j < h; j++){
    //           char c = '.';
    //           if (map_.at(0, i, j) == 1) c = '@';  
    //           for (const Point& p : snake_.body_)
    //                   if (p == Point{i, j}) c = 'O';
    //               if (snake_.body_.back() == Point{i, j}) c = '%';
    //            std::cout << c;
    //       }
    //       std::cout << "#\n";
    //   }
    //    for (int j = 0; j < h; j++) std::cout << "#"; 
    //}
};
