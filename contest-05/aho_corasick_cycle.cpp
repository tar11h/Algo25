#include <array>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

const int ALPHABET_SIZE = 2;

struct AhoCorasick {
  std::vector<std::array<int, ALPHABET_SIZE>> children;
  std::vector<std::array<int, ALPHABET_SIZE>> go_table;
  std::vector<int> link_suffix;
  std::vector<bool> is_pattern_end_node;
  std::vector<bool> is_suppressing_node;
  int num_nodes;

  std::vector<bool> visited_dfs;
  std::vector<bool> recursion_stack_dfs;
  bool cycle_found;

  AhoCorasick(int max_total_pattern_length) {
    int estimated_max_nodes = max_total_pattern_length + 1;
    children.resize(estimated_max_nodes);
    for (int i = 0; i < estimated_max_nodes; ++i) {
      children[i].fill(0);
    }
    is_pattern_end_node.resize(estimated_max_nodes, false);
    num_nodes = 1;
    cycle_found = false;
  }

  void add_pattern(const std::string& s) {
    int current_node = 0;
    for (char ch : s) {
      int char_val = ch - '0';
      if (children[current_node][char_val] == 0) {
        if (num_nodes >= children.size()) {
          int new_size = children.size() * 2;
          if (new_size <= num_nodes) new_size = num_nodes + 1;
          children.resize(new_size);
          is_pattern_end_node.resize(new_size);
        }
        children[current_node][char_val] = num_nodes++;
      }
      current_node = children[current_node][char_val];
    }
    is_pattern_end_node[current_node] = true;
  }

  void build_automaton() {
    link_suffix.assign(num_nodes, 0);
    go_table.assign(num_nodes, std::array<int, ALPHABET_SIZE>{0, 0});
    is_suppressing_node.assign(num_nodes, false);

    std::queue<int> q_bfs;

    is_suppressing_node[0] = is_pattern_end_node[0];

    for (int c = 0; c < ALPHABET_SIZE; ++c) {
      if (children[0][c] != 0) {
        int child_node = children[0][c];
        link_suffix[child_node] = 0;
        go_table[0][c] = child_node;
        q_bfs.push(child_node);
      } else {
        go_table[0][c] = 0;
      }
    }

    while (!q_bfs.empty()) {
      int u = q_bfs.front();
      q_bfs.pop();

      is_suppressing_node[u] =
          is_pattern_end_node[u] || is_suppressing_node[link_suffix[u]];

      for (int c = 0; c < ALPHABET_SIZE; ++c) {
        if (children[u][c] != 0) {
          int v_child = children[u][c];
          link_suffix[v_child] = go_table[link_suffix[u]][c];
          go_table[u][c] = v_child;
          q_bfs.push(v_child);
        } else {
          go_table[u][c] = go_table[link_suffix[u]][c];
        }
      }
    }
  }

  void find_cycle_dfs(int u) {
    if (cycle_found) return;

    visited_dfs[u] = true;
    recursion_stack_dfs[u] = true;

    for (int c = 0; c < ALPHABET_SIZE; ++c) {
      if (cycle_found) return;

      int v_next_state = go_table[u][c];

      if (is_suppressing_node[v_next_state]) {
        continue;
      }

      if (recursion_stack_dfs[v_next_state]) {
        cycle_found = true;
        return;
      }

      if (!visited_dfs[v_next_state]) {
        find_cycle_dfs(v_next_state);
        if (cycle_found) return;
      }
    }
    recursion_stack_dfs[u] = false;
  }

  bool can_mutate_infinitely() {
    if (num_nodes <= 1 && !is_pattern_end_node[0]) {
      return true;
    }

    build_automaton();

    visited_dfs.assign(num_nodes, false);
    recursion_stack_dfs.assign(num_nodes, false);
    cycle_found = false;

    if (!is_suppressing_node[0]) {
      find_cycle_dfs(0);
    }

    return cycle_found;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  int n;
  std::cin >> n;

  if (n == 0) {
    std::cout << "TAK\n";
    return 0;
  }

  std::vector<std::string> patterns(n);
  int total_len = 0;
  for (int i = 0; i < n; ++i) {
    std::cin >> patterns[i];
    total_len += patterns[i].length();
  }

  AhoCorasick ac(total_len > 0 ? total_len : 1);

  for (const std::string& p : patterns) {
    ac.add_pattern(p);
  }

  if (ac.can_mutate_infinitely()) {
    std::cout << "TAK\n";
  } else {
    std::cout << "NIE\n";
  }
}