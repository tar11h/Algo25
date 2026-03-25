#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
std::vector<std::vector<int>> graph;
std::set<int> points;
std::vector<int> tin;
std::vector<int> ret;
std::vector<bool> used;
int timer = 0;

 void dfs(int v, int parent){
    used[v] = true;
    tin[v] = ret[v] = timer++; 
    int child = 0;
    for(int u : graph[v]) {
        if(!used[u]){
            ++child;
            dfs(u, v);
            ret[v] = std::min(ret[v], ret[u]);

            if(ret[u] >= tin[v] && parent != -1) {
                points.insert(v);
            }
        } else {
            ret[v] = std::min(ret[v], tin[u]);
        }
    }

    if (parent == -1 && child >= 2){
        points.insert(v);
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

    for (int i = 1; i <= M; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    for (int i = 1; i <= N; ++i) {
        if (!used[i]) {
            dfs(i, -1);
        }
    }

    std::cout << points.size() << "\n";
    for (int point : points) {
        std::cout << point << " ";
    }
}