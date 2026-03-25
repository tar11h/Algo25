#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <climits>
#include <vector>

struct Edge {
    int to;
    int capacity;
    int flow;
    int reverse_edge_index;
    int original_edge_index;

    int residual() const {
        return capacity - flow;
    }
};

using Graph = std::vector<std::vector<Edge>>;
const int INF  = INT_MAX;

void add_edge(Graph& graph, int u, int v, int capacity, int index) {
    int u_rev_index = graph[v].size();
    int v_rev_index = graph[u].size();

    graph[u].push_back({v, capacity, 0, u_rev_index, index});
    graph[v].push_back({u, capacity, 0, v_rev_index, index});
}

bool bfs(const Graph& graph, int s, int t, std::vector<std::pair<int, int>>& parent) {
    int n = graph.size();
    std::fill(parent.begin(), parent.end(), std::make_pair(-1, -1));
    std::queue<std::pair<int, int>> q;

    q.push({s, INF});
    parent[s] = {s, -1};

    while(!q.empty()) {
        int u = q.front().first;
        int current_flow = q.front().second;
        q.pop();

        for (int i = 0; i < graph[u].size(); ++i) {
            const auto& edge = graph[u][i];

            if(parent[edge.to].first == -1 && edge.residual() > 0) {
                parent[edge.to] = {u, i};
                int next_flow = std::min(current_flow, edge.residual());
                if (edge.to == t) {
                    return true;
                }
                q.push({edge.to, next_flow});
            }
        }
    }
    return false;
}

long long edmonsKarp(Graph& graph, int s, int t) {
    long long maxFlow= 0;
    int n = graph.size();
    std::vector<std::pair<int, int>> parent(n);

    while(bfs(graph, s, t, parent)) {
        int pathFlow = INF;

        for(int v = t; v != s; v = parent[v].first) {
            int u = parent[v].first;
            int edge_index = parent[v].second;
            pathFlow = std::min(pathFlow, graph[u][edge_index].residual());
        }

        for(int v = t; v != s; v = parent[v].first) {
            int u = parent[v].first;
            int edge_index = parent[v].second;
            int reverse_edge_index = graph[u][edge_index].reverse_edge_index;

            graph[u][edge_index].flow += pathFlow;

            graph[v][reverse_edge_index].flow -= pathFlow;
        }

        maxFlow += pathFlow;
    }
    return maxFlow;
}

void findReachable(const Graph& graph, int u, std::vector<bool>& visited) {
    visited[u] = true;
    for(const auto& edge : graph[u]) {
        if(!visited[edge.to] && edge.residual() > 0) {
            findReachable(graph, edge.to, visited);
        }
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n;
    int m;

    std::cin >> n >> m;

    Graph graph(n + 1);

    for(int i = 1; i <= m; ++i) {
        int u;
        int v;
        int cap;
        std::cin >> u >> v >> cap;
        add_edge(graph, u, v, cap, i);
    }

    int source = 1;
    int sink = n;

    long long maxFlow = edmonsKarp(graph, source, sink);

    std::vector<bool> reachable(n + 1, false);

    findReachable(graph, source, reachable);

    std::vector<int> cut_edge_indices;
    for(int u = 1; u <= n; ++u) {
        if(reachable[u]) {
            for (const auto& edge : graph[u]) {
                if(!reachable[edge.to]) {
                    cut_edge_indices.push_back(edge.original_edge_index);
                }
            }
        }
    }

    std::sort(cut_edge_indices.begin(), cut_edge_indices.end());
    cut_edge_indices.erase(std::unique(cut_edge_indices.begin(), cut_edge_indices.end()), cut_edge_indices.end());

    std::cout << cut_edge_indices.size() << " " << maxFlow << "\n";
    for (int i = 0; i < cut_edge_indices.size(); ++i) {
        std::cout << cut_edge_indices[i] << " ";
    }
}