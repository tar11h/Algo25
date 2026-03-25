#include <iostream>
#include <vector>
#include <algorithm>

std::vector<std::vector<int>> graph;
std::vector<int> color;
std::vector<int> result;

bool dfs(int v) {
    color[v] = 1;
    for (int u : graph[v]) {
        if (color[u] == 1) {
            return false;
        }
        if (color[u] == 0 && !dfs(u)) {
            return false;
        }
    }
    color[v] = 2;
    result.push_back(v);
    return true;
}

int main() {
    int N;
    int M;

    std::cin >> N >> M;

    graph.resize(N + 1);
    color.resize(N + 1, 0);\

    for (int i = 0; i < M; ++i) {
        int a;
        int b;
        std::cin >> a >> b;
        graph[a].push_back(b);
    }

    bool isPossible = true;
    
    for (int v = 1; v <= N; ++v) {
        if (color[v] == 0 && !dfs(v)) {
            isPossible = false;
            break;
        }
    }

    if (!isPossible) {
        std::cout << -1;
    } else {
        reverse(result.begin(), result.end());
        for (int v : result) {
            std::cout << v << " ";
        }
    }
}