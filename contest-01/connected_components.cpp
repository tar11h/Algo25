#include <iostream>
#include <vector>
#include <algorithm>

std::vector<std::vector<int>> graph;
std::vector<int> component;
std::vector<std::vector<int>> components;

void dfs(int v, int num) {
    component[v] = num;
    components[num].push_back(v);
    for (int u : graph[v]) {
        if (!component[u]) {
            dfs(u, num);
        }
    }
}

int main() {
    int N, M;

    std::cin >> N >> M;

    graph.resize(N + 1);
    component.resize(N + 1, 0);
    components.resize(N + 1);

    for (int i = 0; i < M; ++i) {
        int a, b;
        std::cin >> a >> b;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    int num = 0;
    for (int v = 1; v <= N; ++v) {
        if (!component[v]) {
            dfs(v, ++num);
        }
    }
    
    std::cout << num << "\n";
    for (int i = 1; i <= num; ++i) {
        std::cout << components[i].size() << "\n";
        for (int v : components[i]) {
            std::cout << v << " ";
        }
        std::cout << "\n";
    }
}