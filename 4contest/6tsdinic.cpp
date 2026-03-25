#include <iostream>
#include <map>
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

void add_edge_mf(Graph& graph, int u, int v, ll cap) {
  if (u < 0 || u >= graph.size() || v < 0 || v >= graph.size()) return;
  int v_rev_index = graph[u].size();
  int u_rev_index = graph[v].size();
  graph[u].push_back({v, cap, 0LL, u_rev_index});
  graph[v].push_back({u, 0LL, 0LL, v_rev_index});
}

ll residual_mf(const Edge& edge) { return edge.capacity - edge.flow; }

bool bfs_dinic_mf(const Graph& graph, int s, int t, std::vector<int>& level) {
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
      if (level[edge.to] < 0 && residual_mf(edge) > 0) {
        level[edge.to] = level[u] + 1;
        q.push(edge.to);
      }
    }
  }
  return level[t] != -1;
}

ll dfs_dinic_mf(Graph& graph, int u, int t, ll pushed_limit,
                const std::vector<int>& level, std::vector<int>& ptr) {
  if (pushed_limit == 0 || u == t) return pushed_limit;
  int n_nodes = graph.size();
  if (u < 0 || u >= n_nodes) return 0LL;

  ll total_flow_pushed_from_u = 0LL;
  for (int& edge_idx = ptr[u]; edge_idx < graph[u].size(); ++edge_idx) {
    Edge& edge = graph[u][edge_idx];
    int v = edge.to;
    ll current_residual = residual_mf(edge);

    if (v < 0 || v >= n_nodes || level[v] != level[u] + 1 ||
        current_residual == 0)
      continue;

    ll can_push_down =
        std::min(pushed_limit - total_flow_pushed_from_u, current_residual);
    if (can_push_down <= 0) continue;

    ll flow_pushed_down = dfs_dinic_mf(graph, v, t, can_push_down, level, ptr);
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

ll dinic_mf(Graph& graph, int s, int t) {
  ll maxFlow = 0LL;
  int n_nodes = graph.size();
  if (n_nodes == 0 || s < 0 || s >= n_nodes || t < 0 || t >= n_nodes)
    return 0LL;
  std::vector<int> level(n_nodes);
  std::vector<int> ptr(n_nodes);
  while (bfs_dinic_mf(graph, s, t, level)) {
    std::fill(ptr.begin(), ptr.end(), 0);
    while (ll pushed = dfs_dinic_mf(graph, s, t, LL_INF, level, ptr)) {
      if (pushed == 0) break;
      maxFlow += pushed;
    }
  }
  return maxFlow;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  int n;
  std::cin >> n;

  std::vector<ll> wins(n + 1);
  for (int i = 1; i <= n; ++i) {
    std::cin >> wins[i];
  }

  std::vector<ll> remaining(n + 1);
  for (int i = 1; i <= n; ++i) {
    std::cin >> remaining[i];
  }

  std::vector<std::vector<ll>> games(n + 1, std::vector<ll>(n + 1));
  ll total_remaining_division_games_capacity = 0;
  std::vector<std::tuple<int, int, ll>> game_list;

  for (int i = 1; i <= n; ++i) {
    for (int j = 1; j <= n; ++j) {
      std::cin >> games[i][j];
      if (i < j && games[i][j] > 0) {
        total_remaining_division_games_capacity += games[i][j];
        game_list.emplace_back(i, j, games[i][j]);
      }
    }
  }

  ll W1_max = wins[1] + remaining[1];

  for (int i = 2; i <= n; ++i) {
    if (wins[i] > W1_max) {
      std::cout << "NO\n";
      return 0;
    }
  }

  int S_NODE = 0;
  int num_teams = n;
  int num_games = game_list.size();
  int game_node_start_index = num_teams + 1;
  int T_NODE = game_node_start_index + num_games;
  int num_flow_nodes = T_NODE + 1;
  Graph flow_graph(num_flow_nodes);

  for (int game_idx = 0; game_idx < num_games; ++game_idx) {
    int i, j;
    ll capacity;
    std::tie(i, j, capacity) = game_list[game_idx];

    if (i < 1 || i > n || j < 1 || j > n || capacity <= 0) continue;

    int game_node = game_node_start_index + game_idx;

    add_edge_mf(flow_graph, S_NODE, game_node, capacity);

    add_edge_mf(flow_graph, game_node, i, LL_INF);
    add_edge_mf(flow_graph, game_node, j, LL_INF);
  }

  for (int i = 1; i <= n; ++i) {
    ll team_capacity = W1_max - wins[i];
    team_capacity = std::max(0LL, team_capacity);
    add_edge_mf(flow_graph, i, T_NODE, team_capacity);
  }

  ll max_flow_value = dinic_mf(flow_graph, S_NODE, T_NODE);

  if (max_flow_value == total_remaining_division_games_capacity) {
    std::cout << "YES\n";
  } else {
    std::cout << "NO\n";
  }
}