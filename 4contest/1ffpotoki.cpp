#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>

struct Edge {
    int to;
    int capacity;
    int flow;

    int residual() const {
        return capacity - flow;
    }
};

using Graph = std::vector<std::vector<Edge>>;

bool dfs(const Graph& graph, int u1, int t1, std::vector<int>& parent, std::vector<bool>& visited) {
    visited[u1] = true;
    if(u1 == t1) {
        return true;
    }

    for (const auto& edge : graph[u1]) {
        if(!visited[edge.to] && edge.residual() > 0) {
            parent[edge.to] = u1;
            if (dfs(graph, edge.to, t1, parent, visited)) {
                return true;
            }
        }
    }
    return false;
}

int fordFulkerson(Graph& graph, int s1, int t1) {
    int maxFlow = 0;
    std::vector<int> parent(graph.size());

    while (true) {
        std::fill(parent.begin(), parent.end(), 0);
        std::vector<bool> visited(graph.size(), false);

        if(!dfs(graph, s1, t1, parent, visited)) {
            break;
        }

        int pathFlow = INT_MAX;

        for (int v1 = t1; v1 != s1; v1 = parent[v1]) {
            int u1 = parent[v1];
            for(const auto& edge : graph[u1]) {
                if(edge.to == v1) {
                    pathFlow = std::min(pathFlow, edge.residual());
                    break;
                }
            }
        }

        for (int v1 = t1; v1 != s1; v1 = parent[v1]) {
            int u1 = parent[v1];
            for (auto& edge : graph[u1]) {
                if (edge.to == v1) {
                    edge.flow += pathFlow;
                    break;
                }
            }

           bool foundReverse = false;
           for (auto& edge : graph[v1]) {
            if (edge.to == u1) {
                edge.flow -= pathFlow;
                foundReverse = true;
                break;
            }
           }
           if (!foundReverse) {
            graph[v1].push_back({u1, 0, -pathFlow});
           } 
        }

        maxFlow += pathFlow;
    }

    return maxFlow;
}

int main() {
    int n1;
    int m1;
    std::cin >> n1 >> m1;

    Graph graph(n1 + 1);

    for (int i = 0; i < m1; ++i) {
        int u1;
        int v1;
        int cap;
        std::cin >> u1 >> v1 >> cap;
        graph[u1].push_back({v1, cap, 0});
    }

    int maxFlow = fordFulkerson(graph, 1, n1);

    std::cout << maxFlow;
}