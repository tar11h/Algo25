#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

using ll = long long;

struct Edge {
  int to;
  ll capacity;
  ll flow;
  int reverse_edge_index;
};

using Graph = std::vector<std::vector<Edge>>;
const ll LL_INF = 1e18;

void add_edge_mf(Graph &graph, int u, int v, ll cap) {
  if (u < 0 || v < 0 || u >= graph.size() || v >= graph.size()) return;
  int v_rev_index = graph[u].size();
  int u_rev_index = graph[v].size();
  graph[u].push_back({v, cap, 0LL, u_rev_index});
  graph[v].push_back({u, 0LL, 0LL, v_rev_index});
}

ll residual_mf(const Edge &edge) { return edge.capacity - edge.flow; }

bool bfs_dinic_mf(const Graph &graph, int s, int t, std::vector<int> &level) {
  int n_nodes = graph.size();
  if (n_nodes == 0 || s < 0 || s >= n_nodes || t < 0 || t >= n_nodes)
    return false;
  std::fill(level.begin(), level.end(), -1);
  level[s] = 0;
  std::queue<int> q;
  q.push(s);
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    if (u < 0 || u > graph.size()) continue;
    for (const auto &edge : graph[u]) {
      if (edge.to < 0 || edge.to >= n_nodes) continue;
      if (level[edge.to] < 0 && residual_mf(edge) > 0) {
        level[edge.to] = level[u] + 1;
        q.push(edge.to);
      }
    }
  }
  return level[t] != -1;
}

long long dfs_dinic_mf(Graph &graph, int u, int t, long long pushed_limit,
                       const std::vector<int> &level, std::vector<int> &ptr) {
  if (pushed_limit == 0 || u == t) return pushed_limit;
  int n_nodes = graph.size();
  if (u < 0 || u >= n_nodes) return 0LL;
  long long total_flow_pushed_from_u = 0LL;
  for (int &edge_idx = ptr[u]; edge_idx < graph[u].size(); ++edge_idx) {
    Edge &edge = graph[u][edge_idx];
    int v = edge.to;
    long long current_residual = residual_mf(edge);
    if (v < 0 || v >= n_nodes || level[v] != level[u] + 1 ||
        current_residual == 0)
      continue;
    long long can_push_down =
        std::min(pushed_limit - total_flow_pushed_from_u, current_residual);
    if (can_push_down <= 0) continue;
    long long flow_pushed_down =
        dfs_dinic_mf(graph, v, t, can_push_down, level, ptr);
    if (flow_pushed_down == 0) continue;
    edge.flow += flow_pushed_down;
    int reverse_edge_index = edge.reverse_edge_index;
    if (v >= 0 && v < graph.size() && reverse_edge_index >= 0 &&
        reverse_edge_index < graph[v].size()) {
      graph[v][reverse_edge_index].flow -= flow_pushed_down;
    }
    total_flow_pushed_from_u += flow_pushed_down;
    if (total_flow_pushed_from_u == pushed_limit) break;
  }
  return total_flow_pushed_from_u;
}

long long dinic_mf(Graph &graph, int s, int t) {
  long long maxFlow = 0LL;
  int n_nodes = graph.size();
  if (n_nodes == 0 || s < 0 || s >= n_nodes || t < 0 || t >= n_nodes)
    return 0LL;
  std::vector<int> level(n_nodes);
  std::vector<int> ptr(n_nodes);
  while (bfs_dinic_mf(graph, s, t, level)) {
    std::fill(ptr.begin(), ptr.end(), 0);
    while (long long pushed = dfs_dinic_mf(graph, s, t, LL_INF, level, ptr)) {
      if (pushed == 0) break;
      maxFlow += pushed;
    }
  }
  return maxFlow;
}

void findReachable_mf(const Graph &graph, int u, std::vector<bool> &visited) {
  if (u < 0 || u >= graph.size() || visited[u]) return;
  visited[u] = true;
  for (const auto &edge : graph[u]) {
    if (edge.to < 0 || edge.to >= graph.size()) continue;
    if (!visited[edge.to] && residual_mf(edge) > 0) {
      findReachable_mf(graph, edge.to, visited);
    }
  }
}

struct OriginalEdge {
  int u;
  int v;
  int id;
};

std::vector<OriginalEdge> original_edges_list;
int N_nodes;
int M_edges;
std::vector<int> current_best_s_nodes;

bool check(double g) {
  ll Q = N_nodes + 1;
  ll P = static_cast<ll>(floor(g * Q));

  int S_NODE = 0;
  int T_NODE = N_nodes + M_edges + 1;
  int num_flow_nodes = N_nodes + M_edges + 2;
  Graph flow_graph(num_flow_nodes);

  for (int i = 0; i < M_edges; ++i) {
    int edge_node = N_nodes + 1 + i;
    int u = original_edges_list[i].u;
    int v = original_edges_list[i].v;
    if (u < 1 || u > N_nodes || v < 1 || v > N_nodes ||
        edge_node >= num_flow_nodes)
      continue;

    add_edge_mf(flow_graph, S_NODE, edge_node, Q);
    add_edge_mf(flow_graph, edge_node, u, LL_INF);
    add_edge_mf(flow_graph, edge_node, v, LL_INF);
  }

  for (int u = 1; u <= N_nodes; ++u) {
    if (P >= 0) {
      add_edge_mf(flow_graph, u, T_NODE, P);
    }
  }

  /*ll min_cut_val =*/dinic_mf(flow_graph, S_NODE, T_NODE);

  std::vector<bool> reachable(num_flow_nodes, false);
  findReachable_mf(flow_graph, S_NODE, reachable);

  std::vector<int> current_S;
  for (int i = 1; i <= N_nodes; ++i) {
    if (reachable[i]) {
      current_S.push_back(i);
    }
  }

  if (!current_S.empty()) {
    current_best_s_nodes = current_S;
    return true;
  } else {
    return false;
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  std::cin >> N_nodes >> M_edges;

  original_edges_list.resize(M_edges);
  for (int i = 0; i < M_edges; ++i) {
    int u, v;
    std::cin >> u >> v;
    original_edges_list[i] = {u, v, i};
  }

  if (M_edges == 0) {
    if (N_nodes >= 1) {
      std::cout << 1 << "\n";
      std::cout << 1 << "\n";
    } else {
      std::cout << 0 << "\n";
    }
    return 0;
  }
  if (N_nodes >= 1) {
    current_best_s_nodes.push_back(1);
  } else {
    std::cout << 0 << "\n";
    return 0;
  }

  double low = 0.0, high = M_edges + 1.0;

  for (int iter = 0; iter < 100; ++iter) {
    double mid_g = low + (high - low) / 2.0;
    if (check(mid_g)) {
      low = mid_g;
    } else {
      high = mid_g;
    }
  }

  if (current_best_s_nodes.empty()) {
    std::cout << 1 << "\n";
    std::cout << 1 << "\n";
  } else {
    std::sort(current_best_s_nodes.begin(), current_best_s_nodes.end());
    std::cout << current_best_s_nodes.size() << "\n";
    for (int i = 0; i < current_best_s_nodes.size(); ++i) {
      std::cout << current_best_s_nodes[i] << "\n";
    }
  }
}