#include <iostream>
#include <vector>
#include <algorithm>

std::vector<std::vector<int>> graph;
std::vector<std::vector<int>> revgraph;
std::vector<int> component;
std::vector<std::vector<int>> components;
std::vector<int> color;
std::vector<int> result;
int num = 0;

void dfs(int v) {
    color[v] = 1;
    for (int u : graph[v]) {
      if(color[u] == 0){
        dfs(u);
      }
    }
    color[v] = 2;
    result.push_back(v);
}

void dfs2(int v) {
    color[v] = 1;
    component[v] = num;
    for (int u : revgraph[v]) {
        if (color[u] == 0) {
            dfs2(u);
        }
    }
}

int main() {
    int N, M;

    std::cin >> N >> M;

    graph.resize(N + 1);
    revgraph.resize(N + 1);
    component.resize(N + 1, 0);
    color.resize(N + 1, 0);

    for (int i = 0; i < M; ++i) {
        int a, b;
        std::cin >> a >> b;
        graph[a].push_back(b);
        revgraph[b].push_back(a);
    }

    for(int v = 1; v <= N; ++v){
        if(color[v] == 0) {
            dfs(v);
        }
    }

    color.assign(N + 1, 0);

    reverse(result.begin(), result.end());

    for(int v : result){
        if(color[v] == 0) {
            dfs2(v);
            ++num;
        }
    }

    std::cout << num << '\n';

    for (int v = 1; v <= N; ++v) {
        std::cout << component[v] + 1 << " ";
    }
}