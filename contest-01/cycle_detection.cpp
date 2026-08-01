#include <iostream>
#include <vector>
#include <algorithm>

std::vector<std::vector<int>> graph;
std::vector<int> cycle;
std::vector<int> color;
std::vector<int> parent;

bool dfs(int v) {
    color[v] = 1;
    for (int u : graph[v]) {
        if (color[u] == 0) {
            parent[u] = v;
            if (dfs(u)) {
                return true;
            }
        } else if (color[u] == 1) {
            for (int x = v; x != u; x = parent[x]) {
                cycle.push_back(x);
            }
            cycle.push_back(u);
            std::reverse(cycle.begin(), cycle.end());
            return true;
        }
    }
    color[v] = 2;
    return false;
}

void print(bool val) {
    if (val) {
        std::cout << "YES\n";
        for (int v : cycle) {
            std::cout << v << " ";
        }
        std::cout << "\n";
    } else {
        std::cout << "NO\n";
    }
}

int main() {
    int N, M;
    std::cin >> N >> M;

    graph.resize(N + 1);
    color.assign(N + 1, 0);
    parent.assign(N + 1, -1);

    for (int i = 0; i < M; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
    }

    bool hasCycle = false;
    for (int v = 1; v <= N; ++v) {
        if (color[v] == 0 && dfs(v)) {
            hasCycle = true;
            break;
        }
    }

    print(hasCycle);
}
