#include <iostream>
#include <vector>
#include <algorithm>

std::vector<std::vector<std::pair<int, int>>> graph;
std::vector<int> bridges;
std::vector<int> tin;
std::vector<int> ret;
std::vector<bool> used;
int timer = 0;

 void dfs(int v, int parent_edge){
    used[v] = true;
    tin[v] = ret[v] = timer++; 
    for(auto &[u, edge] : graph[v]) {
        if(edge == parent_edge)
        continue;
        if(!used[u]){
            dfs(u, edge);
            ret[v] = std::min(ret[v], ret[u]);

            if(ret[u] > tin[v]) {
                bridges.push_back(edge);
            }
        } else {
            ret[v] = std::min(ret[v], tin[u]);
        }
    }
 }

 int main() {
    int N;
    int M;
    std::cin >> N >> M;

    graph.resize(N + 1);
    tin.resize(N + 1);
    ret.resize(N + 1);
    used.resize(N + 1);

    std::vector<std::pair<int, int>> edges(M + 1);
    for (int i = 1; i <= M; ++i) {
        int u, v;
        std::cin >> u >> v;
        edges[i] = {u, v};
        graph[u].emplace_back(v, i);
        graph[v].emplace_back(u, i);
    }

    for (int i = 1; i <= N; ++i) {
        if (!used[i]) {
            dfs(i, -1);
        }
    }

   sort(bridges.begin(), bridges.end());
    std::cout << bridges.size() << "\n";
    for (int bridge : bridges) {
        std::cout << bridge << " ";
    }
}