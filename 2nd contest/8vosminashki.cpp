#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <string>
#include <cstdint>
#include <algorithm>

using Vertex = uint32_t;

int FindZeroPos(Vertex state) {
    std::vector<bool> occupied(9, false);
    for(int kt = 1; kt <= 8; ++kt) {
        int idx = kt - 1;
        int pos = (state >> (4 * idx)) & 0xF;
        if(pos >= 0 && pos < 9) occupied[pos] = true;
    }
    for (int i = 0; i < 9; ++i) {
        if (!occupied[i]) return i;
    }
    return -1;
}

class Visitor {
public:
    virtual void DiscoverVertex(Vertex vt) = 0;
    virtual void FinishVertex(Vertex vt) = 0;
    virtual void ExamineEdge(Vertex from, Vertex To) = 0;
    virtual ~Visitor() = default;
};

class ShortestPathVisitor : public Visitor {
public: 
    std::unordered_map<Vertex, std::pair<Vertex, char>> parent;
    std::unordered_map<Vertex, int> distances;
    Vertex start;
    
    ShortestPathVisitor(Vertex st) : start(st) {
        distances[st] = 0;
        parent[st] = {0, '\0'};
    }

    void DiscoverVertex(Vertex vt) override {}
    void FinishVertex(Vertex vt) override {}

    void ExamineEdge(Vertex from, Vertex to) override {
        if(!parent.count(to)) {
            distances[to] = distances[from] + 1;
            int fromz = FindZeroPos(from);
            int toz = FindZeroPos(to);
            char move;
            if (toz == fromz - 3) { move = 'U'; }
            else if (toz == fromz + 3) { move = 'D'; }
            else if (toz == fromz - 1) { move = 'L'; }
            else if (toz == fromz + 1) { move = 'R'; }
            parent[to] = {from, move};
        }
    }

    std::pair<int, std::string> GetResult(Vertex target) {
        if(!distances.count(target)) return {-1, ""};
        std::string path;
        Vertex state = target;
        while (state != start) {
            path += parent[state].second;
            state = parent[state].first;
        }
        reverse(path.begin(), path.end());
        return {(int)path.size(), path};
    }
};

Vertex BoardToState(const std::vector<int>& board) {
    Vertex state = 0;
    for (int kt = 1; kt <= 8; ++kt) {
        for (int i = 0; i < 9; ++i) {
            if (board[i] == kt) {
                int idx = kt - 1;
                state |= (uint32_t(i) & 0xF) << (4 * idx);
                break;
            }
        }
    }
    return state;
}

std::vector<int> StateToBoard(Vertex state) {
    std::vector<int> board(9, 0);
    std::vector<bool> occupied(9, false);
    for (int kt = 1; kt <= 8; ++kt) {
        int idx = kt - 1;
        int pos = (state >> (4 * idx)) & 0xF;
        board[pos] = kt;
        occupied[pos] = true;
    }
    for (int i = 0; i < 9; ++i) {
        if(!occupied[i]) {
            board[i] = 0;
            break;
        }
    }
    return board;
}

bool Solvable(Vertex state) {
    std::vector<int> board = StateToBoard(state);
    int inversions = 0;
    for(int i = 0; i < 9; ++i) {
        for(int j = i + 1; j < 9; ++j) {
            if(board[i] && board[j] && board[i] > board[j]) {
                ++inversions;
            }
        }
    }
    return inversions % 2 == 0;
}

Vertex MoveTile(Vertex state, int from, int to) {
    int tile_to = -1;
    for(int kt = 1; kt <= 8; ++kt) {
        int idx = kt - 1;
        int pos = (state >> (4 * idx)) & 0xF;
        if(pos == to) {
            tile_to = kt;
            break;
        }
    }
    if(tile_to != -1) {
        int idx = tile_to - 1;
        uint32_t mask = ~(0xF << (4 * idx));
        state = (state & mask) | ((uint32_t(from) & 0xF) << (4 * idx));
    }
    return state;
}

template<Vertex G>
struct ZeroHeuristic {
    static constexpr Vertex Goal = G;
    static int compute(Vertex) { return 0; }
};

template<typename Heuristic>
void AStar(const Vertex& start, Visitor& visitor) {
    if(!Solvable(start)) { return; }
    const Vertex target = 0x76543210U;
    using State = std::pair<int, Vertex>;
    std::priority_queue<State, std::vector<State>, std::greater<>> pq;
    pq.emplace(Heuristic::compute(start), start);

    ShortestPathVisitor& spv = dynamic_cast<ShortestPathVisitor&>(visitor);

    while(!pq.empty()) {
        Vertex current = pq.top().second;
        pq.pop();
        visitor.FinishVertex(current);

        if(current == target) { break; }

        int pos0 = FindZeroPos(current);
        int row = pos0 / 3;
        int col = pos0 % 3;

        std::vector<std::pair<int, char>> moves = {
            {pos0 - 3, 'U'},
            {pos0 + 3, 'D'},
            {pos0 - 1, 'L'},
            {pos0 + 1, 'R'}
        };

        for(auto [new_pos, move] : moves) {
            if (new_pos >= 0 && new_pos < 9) {
                int new_row = new_pos / 3;
                int new_col = new_pos % 3;
                if(abs(new_row - row) + abs(new_col -col) == 1) {
                    Vertex next = MoveTile(current, pos0, new_pos);
                    if(!spv.parent.count(next)) {
                        visitor.ExamineEdge(current, next);
                        int gd = spv.distances[current] + 1;
                        int fd = gd + Heuristic::compute(next);
                        pq.emplace(fd, next);
                        visitor.DiscoverVertex(next);
                    }
                }
            }
        }
    }
}

int main() {
    std::vector<int> input(9);

    for(int i = 0; i < 9; ++i) {
        std::cin >> input[i];
    }

    Vertex start = BoardToState(input);

    ShortestPathVisitor visitor(start);
    AStar<ZeroHeuristic<0x76543210U>>(start, visitor);

    auto [moves, path] = visitor.GetResult(0x76543210U);
    std::cout << moves << '\n' << path;
}