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
        std::deque<Point> body_;   // front = tail, back = head


        Snake(Dir d, std::deque<Point> body) : dir_(d), body_(std::move(body)) {
            if (body_.size() < 2)
                throw std::invalid_argument("snake needs at least 2 segments");
        }
        
        // (tail) -=======> (head)
        bool move(Turn t, bool grow = false){
            
            dir_ = turned(dir_, t);
            Point new_head = body_.back() + delta(dir_);
            if (!valid_move()) return false;
            // chack move
            body_.push_back(new_head);
            if (!grow) body_.pop_front();  
            return true;
        }

    private:
        Dir dir_;
        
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
        }
        bool valid_move(){return true;}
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
        map_(width, height, 1), snake_(Snake::Dir::right, {{1, 1}, {2, 1}}){}
 
 
    void draw(){
       int w = map_.width;
       int h = map_.height; 
       std::vector<std::vector<char>> buff;

       for (int j = 0; j < h; j++) std::cout << "#";
       std::cout << "\n";
       for (int i = 0; i < w; i++){
            std::cout << "#";   
           for (int j = 0; j < h; j++){
               char c = '.';
               if (map_.at(0, i, j) == 1) c = '@';  
               for (const Point& p : snake_.body_)
                       if (p == Point{i, j}) c = 'O';
                   if (snake_.body_.back() == Point{i, j}) c = '%';
                std::cout << c;
           }
           std::cout << "#\n";
       }
        for (int j = 0; j < h; j++) std::cout << "#"; 

    }
};


int main(){

    GameState game(10, 10);
    game.draw();
    game.snake_.move(GameState::Snake::Turn::straight, false);
    game.snake_.move(GameState::Snake::Turn::right, false);
    game.snake_.move(GameState::Snake::Turn::straight, true);
    game.snake_.move(GameState::Snake::Turn::straight, true);
    game.draw();
    return 0;
}

