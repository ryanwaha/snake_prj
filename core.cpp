#include<iostream>
#include<deque>
#include<vector>
#include <stdexcept>
#include <random>
#include <algorithm>


struct Point{
    int x = 0;
    int y = 0;
};

Point operator+(Point a, Point b) { return {a.x + b.x, a.y + b.y}; }
bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }
bool operator!=(Point a, Point b) { return a.x != b.x || a.y != b.y; }

enum class Turn{left = -1, straight = 0, right = 1};

class GameState{
private:
    class Snake{
    public:
        enum class Dir{right, down, left, up};
        Dir dir_;
        std::deque<Point> body_;   // front = tail, back = head


        Snake(Dir d, std::deque<Point> body) : dir_(d), body_(std::move(body)) {
            if (body_.size() < 2) throw std::invalid_argument("snake needs at least 2 segments");
        }

        // (tail) -=======> (head)
        Point new_head(Turn t){
            dir_ = turned(dir_, t);
            return body_.back() + delta(dir_);
        }

        bool on_snake(Point tar){
            for (const Point& p: body_) if (tar == p) return true;
            return false;
        }


    private:
        Dir turned(Dir d, Turn t){
            return static_cast<Dir>((static_cast<int>(d) + static_cast<int>(t) + 4) % 4);
        }

        Point delta(Dir d){
            switch (d){
                case Dir::right: return {1, 0};
                case Dir::down:  return {0, 1};
                case Dir::left:  return {-1, 0};
                case Dir::up:    return {0, -1};
            }
            return {0, 0};
        }
    };
    
    bool in_range(Point p){
        return (p.x >= 0 && p.x < map_.width && p.y >= 0 && p.y < map_.height);
    }

public:
    struct Map {
        /*
        layer 0: snake: 1 for body, 2 for head 
        layer 1: food
        layer 2: wall
        */

        int width, height, layer_count;
        std::vector<std::vector<int>> layers;   // layers[layer][y * width + x]
    
        Map(int w, int h, int layerCount = 3): 
            width(w), height(h), layer_count(layerCount),
            layers(layerCount, std::vector<int>(w * h, 0)) {}
    
        int& at(int layer, int x, int y) {
            return layers[layer][y * width + x];
        }
        bool clear_at(int x, int y){
            for (const auto& l: layers) if (l[y * width + x]) return false;
            return true;
        }
        void rand_place(int l, int v = 1){
            std::vector<Point> empty;
            for (int i = 0; i < width - 1; i++){
                for (int j = 0; j < height - 1; j++){
                    if (clear_at(i, j)) empty.push_back({i, j});
                }
            }
        static std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<int> dist(0, empty.size());
        Point rand = empty[dist(rng)];
        layers[l][rand.y * width + rand.x] = v;
        }

    };

    Map map_;
    Snake snake_;
    bool good = true;
    GameState(int width, int height,
            Snake::Dir d = Snake::Dir::right,
            std::deque<Point> init = {{1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}}):
        map_(width, height), snake_(d, init){
            draw_snake();
            map_.at(1, 5, 5) = 1;
            map_.at(2, 10, 10) = 1;
        }

    // main entry
    void next(Turn t){
        Point new_head = snake_.new_head(t);
        if (snake_.on_snake(new_head))  {std::cout << "\nself collide\n"; good = false; return;}
        if (!in_range(new_head))        {std::cout << "\nout of range\n"; good = false; return;}
        if (map_.at(2, new_head.x, new_head.y)) {std::cout << "\nhit wall\n"; good = false; return;}
        snake_.body_.push_back(new_head);

        //ate food
        if (map_.at(1, new_head.x, new_head.y)){    
            map_.at(1, new_head.x, new_head.y) = 0;
            map_.rand_place(1, 1); // KNOWN BUG: food can spawn under the new_head since it is not yet drew onto map_
        }else{
            snake_.body_.pop_front();   // pop tail only if food not eaten
        }
        draw_snake();
    }

    void draw_snake(){
        std::fill(map_.layers[0].begin(), map_.layers[0].end(), 0);
        for (Point p: snake_.body_) map_.at(0, p.x, p.y) = 1;
        Point head = snake_.body_.back();
        map_.at(0, head.x, head.y) = 2;
    }
};
