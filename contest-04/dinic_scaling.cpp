#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

struct Edge {
  int to;
  long long capacity;
  long long flow;
  int reverse_edge_index;
  int original_edge_index;
};

using Graph = std::vector<std::vector<Edge>>;
const long long LL_INF = std::numeric_limits<long long>::max() / 2;

void add_edge(Graph& graph, int u, int v, long long cap, int index) {
  if (u < 1 || u >= graph.size() || v < 1 || v >= graph.size()) return;

  int v_rev_index = graph[u].size();
  int u_rev_index = graph[v].size();

  graph[u].push_back({v, cap, 0LL, u_rev_index, index});
  graph[v].push_back({u, 0LL, 0LL, v_rev_index, -1});
}

long long bfs_residual(const Edge& edge) { return edge.capacity - edge.flow; }

bool bfs_dinic(const Graph& graph, int s, int t, std::vector<int>& level) {
  int n_nodes = graph.size();
  if (n_nodes == 0 || s < 1 || s >= n_nodes || t < 1 || t >= n_nodes)
    return false;

  std::fill(level.begin(), level.end(), -1);
  level[s] = 0;

  std::queue<int> q;
  q.push(s);

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    if (u < 1 || u >= graph.size()) continue;

    for (const auto& edge : graph[u]) {
      if (edge.to < 1 || edge.to >= n_nodes) continue;

      if (level[edge.to] < 0 && bfs_residual(edge) > 0) {
        level[edge.to] = level[u] + 1;
        q.push(edge.to);
      }
    }
  }
  return level[t] != -1;
}

long long dfs_dinic(Graph& graph, int u, int t, long long pushed_limit,
                    const std::vector<int>& level, std::vector<int>& ptr) {
  if (pushed_limit == 0) return 0LL;
  if (u == t) return pushed_limit;

  int n_nodes = graph.size();
  if (u < 1 || u >= n_nodes) return 0LL;

  long long total_flow_pushed_from_u = 0LL;

  for (int& edge_idx = ptr[u]; edge_idx < graph[u].size(); ++edge_idx) {
    Edge& edge = graph[u][edge_idx];
    int v = edge.to;

    if (v < 1 || v >= n_nodes || level[v] != level[u] + 1) {
      continue;
    }

    long long current_residual = bfs_residual(edge);
    if (current_residual == 0) {
      continue;
    }

    long long can_push_down =
        std::min(pushed_limit - total_flow_pushed_from_u, current_residual);
    if (can_push_down <= 0) continue;

    long long flow_pushed_down =
        dfs_dinic(graph, v, t, can_push_down, level, ptr);

    if (flow_pushed_down == 0) {
      continue;
    }

    edge.flow += flow_pushed_down;

    int reverse_edge_index = edge.reverse_edge_index;
    if (v >= 1 && v < graph.size() && reverse_edge_index >= 0 &&
        reverse_edge_index < graph[v].size()) {
      graph[v][reverse_edge_index].flow -= flow_pushed_down;
    }

    total_flow_pushed_from_u += flow_pushed_down;

    if (total_flow_pushed_from_u == pushed_limit) {
      break;
    }
  }

  return total_flow_pushed_from_u;
}

long long dinic(Graph& graph, int s, int t) {
  long long maxFlow = 0LL;
  int n_nodes = graph.size();
  if (n_nodes == 0 || s < 1 || s >= n_nodes || t < 1 || t >= n_nodes)
    return 0LL;

  std::vector<int> level(n_nodes);
  std::vector<int> ptr(n_nodes);

  while (bfs_dinic(graph, s, t, level)) {
    std::fill(ptr.begin(), ptr.end(), 0);
    while (long long pushed = dfs_dinic(graph, s, t, LL_INF, level, ptr)) {
      if (pushed == 0) {
        break;
      }
      maxFlow += pushed;
    }
  }
  return maxFlow;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  int n;
  int m;
  std::cin >> n >> m;

  Graph graph(n + 1);
  std::vector<long long> edge_flows(m + 1, 0LL);

  for (int i = 1; i <= m; ++i) {
    int u;
    int v;
    long long cap;
    std::cin >> u >> v >> cap;
    if (u >= 1 && u <= n && v >= 1 && v <= n && cap >= 0) {
      add_edge(graph, u, v, cap, i);
    }
  }

  int source = 1;
  int sink = n;

  long long max_flow_value = dinic(graph, source, sink);

  for (int u = 1; u <= n; ++u) {
    if (u >= graph.size()) continue;
    for (const auto& edge : graph[u]) {
      if (edge.original_edge_index > 0) {
        if (edge.original_edge_index <= m) {
          edge_flows[edge.original_edge_index] = edge.flow;
        }
      }
    }
  }

  std::cout << max_flow_value << "\n";
  for (int i = 1; i <= m; ++i) {
    std::cout << edge_flows[i] << "\n";
  }
}