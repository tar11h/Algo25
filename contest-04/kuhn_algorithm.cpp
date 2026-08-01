#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using ll = long long;

std::vector<std::vector<int>> adj_kuhn;
std::vector<int> match_kuhn;
std::vector<bool> visited_kuhn;
int current_L_kuhn;

bool try_kuhn_dfs(int u) {
  if (u < 0 || u >= current_L_kuhn || visited_kuhn[u]) {
    return false;
  }
  visited_kuhn[u] = true;
  for (int v : adj_kuhn[u]) {
    if (v < 0 || v >= match_kuhn.size()) continue;
    if (match_kuhn[v] < 0 || try_kuhn_dfs(match_kuhn[v])) {
      match_kuhn[v] = u;
      return true;
    }
  }
  return false;
}

int max_matching_kuhn(int nU, int nV) {
  if (nU <= 0 || nV <= 0) return 0;
  current_L_kuhn = nU;
  match_kuhn.assign(nV, -1);
  if (visited_kuhn.size() != nU) visited_kuhn.resize(nU);

  int matches = 0;
  for (int u = 0; u < nU; ++u) {
    std::fill(visited_kuhn.begin(), visited_kuhn.end(), false);
    if (try_kuhn_dfs(u)) {
      matches++;
    }
  }
  return matches;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  ll M_rows;
  ll N_cols;
  ll A_pair_cost;
  ll B_single_cost;
  std::cin >> M_rows >> N_cols >> A_pair_cost >> B_single_cost;

  std::vector<std::string> grid(M_rows);
  std::vector<std::pair<int, int>> target_cells;
  std::vector<std::pair<int, int>> white_target_cells;
  std::vector<std::pair<int, int>> black_target_cells;
  std::map<std::pair<int, int>, int> white_coord_to_idx;
  std::map<std::pair<int, int>, int> black_coord_to_idx;

  for (int i = 0; i < M_rows; ++i) {
    std::cin >> grid[i];
    for (int j = 0; j < N_cols; ++j) {
      if (grid[i][j] == '*') {
        std::pair<int, int> coord = {i, j};
        target_cells.push_back(coord);
        if ((i + j) % 2 == 0) {
          white_coord_to_idx[coord] = white_target_cells.size();
          white_target_cells.push_back(coord);
        } else {
          black_coord_to_idx[coord] = black_target_cells.size();
          black_target_cells.push_back(coord);
        }
      }
    }
  }

  ll num_target_cells = target_cells.size();
  ll base_cost = num_target_cells * B_single_cost;

  if (A_pair_cost >= 2 * B_single_cost || num_target_cells == 0) {
    std::cout << base_cost << std::endl;
    return 0;
  }

  int L = white_target_cells.size();
  int R = black_target_cells.size();
  adj_kuhn.assign(L, std::vector<int>());

  int dr[] = {-1, 1, 0, 0};
  int dc[] = {0, 0, -1, 1};

  for (int i = 0; i < L; ++i) {
    int r1 = white_target_cells[i].first;
    int c1 = white_target_cells[i].second;

    for (int k = 0; k < 4; ++k) {
      int r2 = r1 + dr[k];
      int c2 = c1 + dc[k];
      std::pair<int, int> neighbor_coord = {r2, c2};

      if (r2 >= 0 && r2 < M_rows && c2 >= 0 && c2 < N_cols &&
          grid[r2][c2] == '*' && (r2 + c2) % 2 != 0) {
        if (black_coord_to_idx.count(neighbor_coord)) {
          int black_idx = black_coord_to_idx[neighbor_coord];
          adj_kuhn[i].push_back(black_idx);
        }
      }
    }
  }

  int match_size = max_matching_kuhn(L, R);

  ll min_total_cost = (num_target_cells - 2 * match_size) * B_single_cost +
                      (ll)match_size * A_pair_cost;

  std::cout << min_total_cost << std::endl;
}