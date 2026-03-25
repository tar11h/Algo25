#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;

const ll INF = 1e18;

struct Flight {
  int st;
  int end;
  int weight;
  int idx;
};

std::pair<bool, std::vector<std::vector<int>>> process_graph(
    int n, int m, const std::vector<Flight>& flights,
    const std::vector<int>& lectures, int k) {
  std::vector<std::vector<ll>> dp(n, std::vector<ll>(n, -INF));
  std::vector<std::vector<int>> next_node(n, std::vector<int>(n, -1));
  std::vector<std::vector<bool>> reachable(n, std::vector<bool>(n, false));

  std::vector<std::vector<int>> adj(n);
  for (int i = 0; i < m; ++i) {
    int u = flights[i].st;
    int v = flights[i].end;
    int w = flights[i].weight;
    dp[u][v] = std::max(dp[u][v], (ll)w);
    next_node[u][v] = v;
    adj[u].push_back(v);
    reachable[u][v] = true;
  }
  for (int i = 0; i < n; ++i) {
    dp[i][i] = 0;
    reachable[i][i] = true;
  }

  for (int k = 0; k < n; ++k) {
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (dp[i][k] != -INF && dp[k][j] != -INF &&
            dp[i][j] < dp[i][k] + dp[k][j]) {
          dp[i][j] = dp[i][k] + dp[k][j];
          next_node[i][j] = next_node[i][k];
        }
      }
    }
  }

  for (int k = 0; k < n; ++k) {
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (reachable[i][k] && reachable[k][j]) {
          reachable[i][j] = true;
        }
      }
    }
  }

  bool has_cycle = false;
  for (int i = 0; i < k - 1 && !has_cycle; ++i) {
    int start = lectures[i];
    int end = lectures[i + 1];
    for (int j = 0; j < n; ++j) {
      if (reachable[start][j] && dp[j][j] > 0 && reachable[j][end]) {
        has_cycle = true;
        break;
      }
    }
  }

  return {has_cycle, next_node};
}

std::vector<int> flight_sequences(
    int n, int k, const std::vector<Flight>& flights,
    const std::vector<int>& lectures,
    const std::vector<std::vector<int>>& next_node) {
  std::vector<int> result;
  std::vector<std::vector<int>> best_flight(n, std::vector<int>(n, -1));

  for (int i = 0; i < (int)flights.size(); ++i) {
    int u = flights[i].st;
    int v = flights[i].end;
    int w = flights[i].weight;
    if (best_flight[u][v] == -1 || flights[best_flight[u][v]].weight < w) {
      best_flight[u][v] = i;
    }
  }

  for (int i = 0; i < k - 1; ++i) {
    int start = lectures[i];
    int end = lectures[i + 1];
    std::vector<int> path;
    int current = start;
    while (current != -1 && current != end) {
      path.push_back(current);
      current = next_node[current][end];
      if (std::find(path.begin(), path.end(), current) != path.end()) break;
    }
    if (current == end) {
      path.push_back(end);
      for (int j = 0; j < (int)path.size() - 1; ++j) {
        int u = path[j];
        int v = path[j + 1];
        int flight_idx = best_flight[u][v];
        if (flight_idx != -1) {
          result.push_back(flights[flight_idx].idx);
        }
      }
    }
  }

  return result;
}

int main() {
  int n;
  int m;
  int k;
  std::cin >> n >> m >> k;

  std::vector<Flight> flights(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> flights[i].st >> flights[i].end >> flights[i].weight;
    --flights[i].st;
    --flights[i].end;
    flights[i].idx = i + 1;
  }

  std::vector<int> lectures(k);
  for (int i = 0; i < k; ++i) {
    std::cin >> lectures[i];
    --lectures[i];
  }

  auto [has_cycle, next_node] = process_graph(n, m, flights, lectures, k);

  if (has_cycle) {
    std::cout << "infinitely kind" << '\n';
  } else {
    std::vector<int> result =
        flight_sequences(n, k, flights, lectures, next_node);
    std::cout << result.size() << '\n';
    for (int i = 0; i < (int)result.size(); ++i) {
      std::cout << result[i] << " ";
    }
    std::cout << '\n';
  }
}