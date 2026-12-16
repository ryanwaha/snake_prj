#include "core.cpp"
#include <queue>

Point get_food(GameState& gs){
    for (int i = 0; i < gs.map.size(); i++){
            if (gs.map[i] == FOOD) return gs.i2p(i);
        }
    return {-1, -1};
}

Point to (Point p, Point tar, GameState gs, Point tail, bool tail_good){
    std::queue<Point> q;
    int sz = gs.map.size();
    std::vector<bool> seen(sz, false);
    std::vector<int> parent(sz, -1);
    const int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};
    q.push(p);
    while (!q.empty()){
        Point pp = q.front();
        q.pop();
        if (seen[gs.p2i(pp)]) continue;
        seen[gs.p2i(pp)] = true;
        for (int i = 0; i < 4; i++){
            int xx = pp.x + dx[i];
            int yy = pp.y + dy[i];
            Point np = {xx, yy};
            if (gs.poor(np)) continue;
            if (!gs.is_safe(gs.p2i(np)) && !(tail_good && np == tail)) continue;
            if (tar == np){
                int go = gs.p2i(np);
                parent[go] = gs.p2i(pp);
                while (parent[go] != gs.p2i(p)){
                    go = parent[go];
                }
                return gs.i2p(go);
            }else{
                q.push(np);
                if (parent[gs.p2i(np)] == -1) parent[gs.p2i(np)] = gs.p2i(pp);
            }
        }
    }
    return {-1, -1};  
}

int get_space (Point p, GameState gs){
    std::queue<Point> q;
    std::vector<bool> seen(gs.map.size(), false);
    const int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};
    int count = 0;
    if (gs.poor(p)) return 0;
    if (!gs.is_safe(gs.p2i(p))) return 0;
 
    q.push(p);
    while (!q.empty()){
        Point pp = q.front();
        // x = q.front().x;
        // y = q.front().y;
        q.pop();
        if (seen[gs.p2i(pp)]) continue;
        seen[gs.p2i(pp)] = true;
        count++;
        for (int i = 0; i < 4; i++){
            int xx = pp.x + dx[i];
            int yy = pp.y + dy[i];
            Point np{xx, yy};
            if (gs.poor(np)) continue;
            if (!gs.is_safe(gs.p2i(np))) continue;
            q.push(np);
        }
    }
    return count;  
}


Turn turn_to(GameState gs, Point goal){
    for (int i = -1; i <= 1; i++){
        Turn t = static_cast<Turn>(i);
        if (gs.new_head(gs.turn(gs.dir, t)) == goal) return t;
    }
    return Turn::straight;
}

int get_max(int sz, int* tar){
    int res = 0;
    int i = 0; 
    int next;
    while (i < sz - 1){
        next = i + 1;
        if (tar[next] > tar[res]) res = next;
        i++; 
    }
    return res;
}
Turn next_move(GameState& gs){
    Point food = get_food(gs);
    Point head = gs.headp;
    Point tail = gs.tailp();

    // try to reach food
    Point goal = to(head, food, gs, tail,  false);
    if (goal != Point{-1, -1}) return turn_to(gs, goal);
    
    //fall back to reaching its own tail    
    std::cout <<"\nfallback\n";
    goal = to(head, tail, gs, tail, true);
    if (goal != Point{-1, -1}) return turn_to(gs, goal);

    //last resort: choose the largest space to go, live a bit longer and hope everything gets fine
    std::cout <<"\nlast resort...\n";
    int space[3] = {};
    for (int i = -1; i <= 1; i++){
        Turn t = static_cast<Turn>(i);
        space[i + 1] = get_space(gs.new_head(gs.turn(gs.dir, t)), gs);
    }
    return static_cast<Turn>(get_max(3, space) - 1);
}