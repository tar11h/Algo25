#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

std::vector<std::vector<std::pair<int, int>>> graph;
std::map<std::pair<int, int>, bool> is_bridge;
std::vector<int> tin;
std::vector<int> ret;
std::vector<bool> used;
std::vector<int> degofcomp;
std::vector<bool> viewed;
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
                is_bridge[{u, v}] = true;
                is_bridge[{v, u}] = true;
            }
        } else {
            ret[v] = std::min(ret[v], tin[u]);
        }
    }
 }

 void dfs2(int v, int num) {
    viewed[v] = true;
    for (auto &[u, edge] : graph[v]) {
        if(is_bridge[{v, u}]){
            degofcomp[num]++;
            continue;
        }
        if(!viewed[u]){ 
      dfs2(u, num);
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
    degofcomp.resize(N + 1);
    viewed.resize(N + 1);

    for (int i = 1; i <= M; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph[u].emplace_back(v, i);
        graph[v].emplace_back(u, i);
    }

    for (int i = 1; i <= N; ++i) {
        if (!used[i]) {
            dfs(i, -1);
        }
    }

    int num = 0;
    for (int v = 1; v <= N; ++v) {
        if (!viewed[v]) {
            dfs2(v, ++num);
        }
    }

    int counter = 0;

    for(int a : degofcomp) {
        if(a == 1){
            ++counter;
        }
    }

    std::cout << (counter + 1) / 2;
}