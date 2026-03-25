#include <algorithm>
#include <iostream>
#include <vector>

int L_count;
int R_count;

std::vector<std::vector<int>> adj;
std::vector<int> matchV;
std::vector<bool> visited;

bool try_kuhn(int u) {
  if (u < 1 || u > L_count || visited[u]) {
    return false;
  }
  visited[u] = true;

  for (int v : adj[u]) {
    if (v < 1 || v > R_count) continue;

    if (matchV[v] == -1 || try_kuhn(matchV[v])) {
      matchV[v] = u;
      return true;
    }
  }
  return false;
}

void solve() {
  std::cin >> L_count >> R_count;

  adj.assign(L_count + 1, std::vector<int>());
  matchV.assign(R_count + 1, -1);
  visited.resize(L_count + 1);

  for (int i = 1; i <= L_count; ++i) {
    int potential_ancestor;
    while (std::cin >> potential_ancestor && potential_ancestor != 0) {
      if (potential_ancestor >= 1 && potential_ancestor <= R_count) {
        adj[i].push_back(potential_ancestor);
      }
    }
  }

  int matching_size = 0;
  for (int i = 1; i <= L_count; ++i) {
    std::fill(visited.begin(), visited.end(), false);
    if (try_kuhn(i)) {
      ++matching_size;
    }
  }

  std::cout << matching_size << '\n';

  std::vector<std::pair<int, int>> result_pairs;
  for (int j = 1; j <= R_count; ++j) {
    if (matchV[j] != -1) {
      result_pairs.push_back({matchV[j], j});
    }
  }

  std::sort(result_pairs.begin(), result_pairs.end());

  for (const auto& p : result_pairs) {
    std::cout << p.first << " " << p.second << '\n';
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  solve();
}