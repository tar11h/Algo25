#include <iostream>
#include <vector>

void dfs(int v, const std::vector<std::vector<int>>& graph,
         std::vector<std::vector<int>>& reach, std::vector<bool>& used) {
  used[v] = true;
  for (int u = 0; u < graph.size(); ++u) {
    if (!used[u] && graph[v][u]) {
      reach[v][u] = 1;
      dfs(u, graph, reach, used);
    }
  }
  for (int u = 0; u < graph.size(); ++u) {
    if (graph[v][u]) {
      for (int w = 0; w < graph.size(); ++w) {
        if (reach[u][w]) {
          reach[v][w] = 1;
        }
      }
    }
  }
}

std::vector<std::vector<int>> transitive_closure(const std::vector<std::vector<int>>& graph) {
   int n = graph.size();
   std::vector<std::vector<int>> reach(n, std::vector<int>(n, 0));
   for(int v = 0; v < n; ++v) {
    reach[v][v] = 1;
    std::vector<bool> used(n, false);
    dfs(v, graph, reach, used);
   }
   return reach; 
}

int main() {
    int n;
    std::cin >> n;
    
    std::vector<std::vector<int>> graph(n, std::vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cin >> graph[i][j];
        }
    }

    std::vector<std::vector<int>> result = transitive_closure(graph);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << result[i][j] << " ";
        }
        std::cout << '\n';
    }
}