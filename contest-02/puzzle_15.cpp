#include <algorithm>
#include <array>
#include <climits>
#include <iostream>
#include <queue>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

using State = std::array<int, 16>;

namespace std {
    template <>
    struct hash<State> {
        std::size_t operator()(const State& s) const noexcept {
            std::size_t seed = 0;
            for (int c : s) {
                seed ^= std::hash<int>{}(c) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
            }
            return seed;
        }
    };
}

int FindZeroPos(const State& state) {
    for (int i = 0; i < 16; ++i) {
        if (state[i] == 0) return i;
    }
    return -1;
}

bool Solvable(const State& state) {
    int inversions = 0;
    for (int i = 0; i < 16; ++i) {
        for (int j = i + 1; j < 16; ++j) {
            if (state[i] && state[j] && state[i] > state[j]) {
                ++inversions;
            }
        }
    }
    int zero_row = FindZeroPos(state) / 4;
    int target_row = 3;
    int row_distance = abs(zero_row - target_row);
    return (inversions + row_distance) % 2 == 0;
}

int Heuristic(const State& state) {
    int manhattan = 0;
    int conflicts = 0;

    for (int i = 0; i < 16; ++i) {
        if (state[i] != 0) {
            int value = state[i] - 1;
            int target_row = value / 4;
            int target_col = value % 4;
            int current_row = i / 4;
            int current_col = i % 4;
            manhattan += abs(target_row - current_row) + abs(target_col - current_col);
        }
    }

    for (int row = 0; row < 4; ++row) {
        std::vector<int> row_tiles;
        for (int col = 0; col < 4; ++col) {
            int pos = row * 4 + col;
            if (state[pos] != 0) {
                int target_row = (state[pos] - 1) / 4;
                if (target_row == row) {
                    row_tiles.push_back(state[pos]);
                }
            }
        }
        for (int i = 0; i < (int)row_tiles.size() - 1; ++i) {
            for (int j = i + 1; j < (int)row_tiles.size(); ++j) {
                int tile1 = row_tiles[i];
                int tile2 = row_tiles[j];
                int target1 = tile1 - 1;
                int target2 = tile2 - 1;
                if (target1 > target2) {
                    conflicts += 2;
                }
            }
        }
    }

    for (int col = 0; col < 4; ++col) {
        std::vector<int> col_tiles;
        for (int row = 0; row < 4; ++row) {
            int pos = row * 4 + col;
            if (state[pos] != 0) {
                int target_col = (state[pos] - 1) % 4;
                if (target_col == col) {
                    col_tiles.push_back(state[pos]);
                }
            }
        }
        for (int i = 0; i < (int)col_tiles.size() - 1; ++i) {
            for (int j = i + 1; j < (int)col_tiles.size(); ++j) {
                int tile1 = col_tiles[i];
                int tile2 = col_tiles[j];
                int target1 = tile1 - 1;
                int target2 = tile2 - 1;
                if (target1 > target2) {
                    conflicts += 2;
                }
            }
        }
    }

    return manhattan + conflicts;
}

State MoveTile(const State& state, int from, int to) {
    State new_state = state;
    std::swap(new_state[from], new_state[to]);
    return new_state;
}

std::pair<int, std::string> AStar(const State& start) {
    if (!Solvable(start)) {
        return {-1, ""};
    }

    State target = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0};
    
    using PQ = std::priority_queue<std::tuple<int, int, State>, std::vector<std::tuple<int, int, State>>, std::greater<>>;
    PQ pq;

    std::unordered_map<State, int> g_scores;
    std::unordered_map<State, std::pair<State, char>> parent;

    g_scores[start] = 0;
    parent[start] = {State{}, '\0'};
    int h_start = Heuristic(start);
    pq.emplace(h_start, 0, start);

    while (!pq.empty()) {
        auto [f, current_g, current] = pq.top();
        pq.pop();

        if (current_g > g_scores[current]) continue;

        if (current == target) {
            std::string path;
            State state = current;
            while (parent[state].second != '\0') {
                path += parent[state].second;
                state = parent[state].first;
            }
            std::reverse(path.begin(), path.end());
            return {static_cast<int>(path.size()), path};
        }

        int pos0 = FindZeroPos(current);
        int row = pos0 / 4;
        int col = pos0 % 4;

        std::vector<std::pair<int, char>> moves = {
            {pos0 - 4, 'D'},
            {pos0 + 4, 'U'},
            {pos0 - 1, 'R'},
            {pos0 + 1, 'L'}
        };

        for (auto [new_pos, move] : moves) {
            if (new_pos >= 0 && new_pos < 16) {
                int new_row = new_pos / 4;
                int new_col = new_pos % 4;
                if (abs(new_row - row) + abs(new_col - col) == 1) {
                    State next = MoveTile(current, pos0, new_pos);
                    int tentative_g = current_g + 1;
                    if (!g_scores.count(next) || tentative_g < g_scores[next]) {
                        g_scores[next] = tentative_g;
                        parent[next] = {current, move};
                        int h = Heuristic(next);
                        int f_new = tentative_g + h;
                        pq.emplace(f_new, tentative_g, next);
                    }
                }
            }
        }
    }
    return {-1, ""};
}

int main() {
    std::vector<int> input(16);
    for (int i = 0; i < 16; ++i) {
        std::cin >> input[i];
    }

    State start;
    for (int i = 0; i < 16; ++i) {
        start[i] = input[i];
    }

    auto [moves, path] = AStar(start);
    std::cout << moves << "\n";
    if (moves != -1) std::cout << path << "\n";
}