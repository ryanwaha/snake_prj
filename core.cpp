#include<iostream>
#include<deque>
#include<vector>
#include <stdexcept>
#include <cstdlib>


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
            if (body_.size() < 2) throw std::invalid_argument("snake needs at least 2 segments");
            if (!check_integrity(body_)) throw std::invalid_argument("snake must not be inconti or overlapped");
        }


        // (tail) -=======> (head)
        Point new_head(Turn t){
            dir_ = turned(dir_, t);
            return body_.back() + delta(dir_);      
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
        bool check_integrity(std::deque<Point> d){
            auto it = d.cbegin();
            auto end = d.cend() - 1;
            while (it != end){
                Point p = *it;
                Point q = *++it;
            
                int dx = p.x - q.x;
                int dy = p.y - q.y;
                        
                if (!(dy == 0 && (dx == 1 || dx == -1)) && !(dx == 0 && (dy == 1 || dy == -1))) 
                    return false;
            }
            return true;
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
    GameState(int width, int height,
            Snake::Dir d = Snake::Dir::right,
            std::deque<Point> init = {{1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {5, 2}}):
        map_(width, height, 3), snake_(d, init){
            map_.at(0, 5, 5) = 1;
            map_.at(1, 10, 10) = 1;
            //map_.at(2, 15, 15) = 1;
        }
    
    bool update(Snake::Turn t){
        if (!move(t)) return false;
        return true;
    }

private:
    bool in_range(Point p){
        return (p.x >= 0 && p.x < map_.width && p.y >= 0 && p.y < map_.height);
    }

    bool collided(Point p){
        return map_.at(1, p.x, p.y);
    }
    bool ate(Point p){
        if (map_.at(0, p.x, p.y)){
            map_.at(0, p.x, p.y) = 0; //TODO: random apple
            return true;
        }
        return false;
    }

    bool move(Snake::Turn t){
        Point head = snake_.new_head(t);
        if (!in_range(head)) return false;
        for (const Point& p: snake_.body_) if (head == p) return false;
        snake_.body_.push_back(head);

        if (!ate(head)) {
            snake_.body_.pop_front();  
        }

        if (collided(head)) return false;
        return true;
    }
};
