#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <set>
#include <tuple>
#include <vector>

struct Edge {
  int to;
  int capacity;
  int flow;
  int reversal_edge_index;
};

using Graph = std::vector<std::vector<Edge>>;
const int capacity_INF = 50 * 50 + 1;

int m_grid;
int n_grid;

int get_cell_index(int x, int y) {
  if (x < 1 || x > m_grid || y < 1 || y > n_grid) return -1;
  return (x - 1) * n_grid + (y - 1);
}

int get_node_index(int x, int y, int type) {
  int cell_idx = get_cell_index(x, y);
  if (cell_idx < 0) {
    return -1;
  }
  return 2 * cell_idx + type;
}

std::pair<int, int> get_coords_from_node(int node_index) {
  if (node_index < 0) {
    return {-1, -1};
  }
  int cell_index = node_index / 2;
  int x = (cell_index / n_grid) + 1;
  int y = (cell_index % n_grid) + 1;
  return {x, y};
}

void add_edge(Graph& graph, int u, int v, int cap) {
  if (u < 0 || u >= graph.size() || v < 0 || v >= graph.size()) return;
  int v_rev_index = graph[u].size();
  int u_rev_index = graph[v].size();
  graph[u].push_back({v, cap, 0, u_rev_index});
  graph[v].push_back({u, 0, 0, v_rev_index});
}

int bfs_residual(const Edge& edge) { return edge.capacity - edge.flow; }

bool bfs_dinic(const Graph& graph, int s, int t, std::vector<int>& level) {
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

    if (u < 0 || u >= graph.size()) continue;

    for (const auto& edge : graph[u]) {
      if (edge.to < 0 || edge.to >= n_nodes) continue;

      if (level[edge.to] < 0 && bfs_residual(edge) > 0) {
        level[edge.to] = level[u] + 1;
        q.push(edge.to);
      }
    }
  }

  return level[t] != -1;
}

int dfs_dinic(Graph& graph, int u, int t, int pushed_limit,
              const std::vector<int>& level, std::vector<int>& ptr) {
  if (pushed_limit == 0) {
    return 0;
  }
  if (u == t) return pushed_limit;

  int n_nodes = graph.size();
  if (u < 0 || u >= n_nodes) return 0;

  int total_flow_pushed_from_u = 0;

  for (int& edge_idx = ptr[u]; edge_idx < graph[u].size(); ++edge_idx) {
    Edge& edge = graph[u][edge_idx];
    int v = edge.to;

    if (v < 0 || v >= n_nodes || level[v] != level[u] + 1 ||
        bfs_residual(edge) == 0) {
      continue;
    }

    int can_push_down =
        std::min(pushed_limit - total_flow_pushed_from_u, bfs_residual(edge));
    if (can_push_down <= 0) continue;

    int flow_pushed_down = dfs_dinic(graph, v, t, can_push_down, level, ptr);

    if (flow_pushed_down == 0) {
      continue;
    }

    edge.flow += flow_pushed_down;

    int reverse_edge_idx = edge.reversal_edge_index;
    graph[v][reverse_edge_idx].flow -= flow_pushed_down;

    total_flow_pushed_from_u += flow_pushed_down;

    if (total_flow_pushed_from_u == pushed_limit) {
      break;
    }
  }
  return total_flow_pushed_from_u;
}

int dinic(Graph& graph, int s, int t) {
  int maxFlow = 0;
  int n_nodes = graph.size();
  if (n_nodes == 0 || s < 0 || s >= n_nodes || t < 0 || t >= n_nodes) return 0;

  std::vector<int> level(n_nodes);
  std::vector<int> ptr(n_nodes);

  while (bfs_dinic(graph, s, t, level)) {
    std::fill(ptr.begin(), ptr.end(), 0);

    while (int pushed = dfs_dinic(graph, s, t, capacity_INF, level, ptr)) {
      if (pushed == 0) {
        break;
      }
      maxFlow += pushed;
    }
  }
  return maxFlow;
}

void findReachable(const Graph& graph, int u, std::vector<bool>& visited) {
  if (u < 0 || u >= graph.size() || visited[u]) {
    return;
  }
  visited[u] = true;
  for (const auto& edge : graph[u]) {
    if (edge.to < 0 || edge.to >= graph.size()) continue;
    if (!visited[edge.to] && bfs_residual(edge) > 0) {
      findReachable(graph, edge.to, visited);
    }
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  std::cin >> m_grid >> n_grid;

  int k;
  int l;
  std::cin >> k >> l;

  std::set<std::pair<int, int>> pre_blocked;

  for (int i = 0; i < k; ++i) {
    int r;
    int c;
    std::cin >> r >> c;
    pre_blocked.insert({r, c});
  }

  std::set<std::pair<int, int>> can_block_set;
  std::vector<std::pair<int, int>> can_block_coords;
  for (int i = 0; i < l; ++i) {
    int r;
    int c;
    std::cin >> r >> c;
    can_block_set.insert({r, c});
    can_block_coords.push_back({r, c});
  }

  int xR;
  int yR;
  int xT;
  int yT;
  std::cin >> xR >> yR >> xT >> yT;
  std::pair<int, int> R_coord = {xR, yR};
  std::pair<int, int> T_coord = {xT, yT};

  if (pre_blocked.count(R_coord) || pre_blocked.count(T_coord) ||
      R_coord == T_coord) {
    std::cout << 0 << "\n";
    return 0;
  }

  int num_nodes = 2 * m_grid * n_grid;
  Graph graph(num_nodes);

  int dr[] = {-1, 1, 0, 0};
  int dc[] = {0, 0, -1, 1};

  for (int r = 1; r <= m_grid; ++r) {
    for (int c = 1; c <= n_grid; ++c) {
      std::pair<int, int> current_cord = {r, c};
      if (pre_blocked.count(current_cord)) continue;

      int v_in = get_node_index(r, c, 0);
      int v_out = get_node_index(r, c, 1);
      if (v_in == -1 || v_out == -1) continue;

      int internal_capacity;
      if (current_cord == R_coord || current_cord == T_coord) {
        internal_capacity = capacity_INF;
      } else if (can_block_set.count(current_cord)) {
        internal_capacity = 1;
      } else {
        internal_capacity = capacity_INF;
      }
      add_edge(graph, v_in, v_out, internal_capacity);

      for (int i = 0; i < 4; ++i) {
        int nr = r + dr[i];
        int nc = c + dc[i];
        std::pair<int, int> neighbor_coord = {nr, nc};
        if (nr >= 1 && nr <= m_grid && nc >= 1 && nc <= n_grid &&
            !pre_blocked.count(neighbor_coord)) {
          int neighbor_in = get_node_index(nr, nc, 0);
          if (neighbor_in != -1) {
            add_edge(graph, v_out, neighbor_in, capacity_INF);
          }
        }
      }
    }
  }

  int source_node = get_node_index(xR, yR, 1);
  int sink_node = get_node_index(xT, yT, 0);

  if (source_node < 0 || source_node >= num_nodes || sink_node < 0 ||
      sink_node >= num_nodes) {
    std::cout << 0 << "\n";
    return 0;
  }

  int min_cut_cost = dinic(graph, source_node, sink_node);

  if (min_cut_cost >= capacity_INF) {
    std::cout << -1 << "\n";
  } else {
    std::cout << min_cut_cost << "\n";
    if (min_cut_cost > 0) {
      std::vector<bool> reachable(num_nodes, false);
      findReachable(graph, source_node, reachable);

      std::vector<std::pair<int, int>> result_coords;
      for (const auto& coord : can_block_coords) {
        int r = coord.first;
        int c = coord.second;
        int v_in = get_node_index(r, c, 0);
        int v_out = get_node_index(r, c, 1);

        if (v_in != 1 && v_in < num_nodes && v_out != -1 && v_out < num_nodes) {
          if (reachable[v_in] && !reachable[v_out]) {
            result_coords.push_back({r, c});
          }
        }
      }
      for (const auto& coord : result_coords) {
        std::cout << coord.first << " " << coord.second << "\n";
      }
    }
  }
}