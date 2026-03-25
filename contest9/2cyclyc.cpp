#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct HashPair {
  long long h1 = 0;
  long long h2 = 0;

  bool operator<(const HashPair& other) const {
    if (h1 != other.h1) {
      return h1 < other.h1;
    }
    return h2 < other.h2;
  }
};

long long G_P1, G_M1;
long long G_P2, G_M2;
std::vector<long long> G_P1_POW;
std::vector<long long> G_P2_POW;
bool G_POWERS_PRECOMPUTED = false;

void precompute_hashing_globals(int max_len, long long p1_val = 31,
                                long long m1_val = 1e9 + 7,
                                long long p2_val = 53,
                                long long m2_val = 1e9 + 9) {
  if (G_POWERS_PRECOMPUTED && G_P1_POW.size() >= (size_t)max_len + 1 &&
      G_P1 == p1_val && G_M1 == m1_val && G_P2 == p2_val && G_M2 == m2_val) {
    return;
  }

  G_P1 = p1_val;
  G_M1 = m1_val;
  G_P2 = p2_val;
  G_M2 = m2_val;

  G_P1_POW.assign(max_len + 1, 0);
  G_P2_POW.assign(max_len + 1, 0);
  G_P1_POW[0] = 1;
  G_P2_POW[0] = 1;
  for (int i = 1; i <= max_len; ++i) {
    G_P1_POW[i] = (G_P1_POW[i - 1] * G_P1) % G_M1;
    G_P2_POW[i] = (G_P2_POW[i - 1] * G_P2) % G_M2;
  }
  G_POWERS_PRECOMPUTED = true;
}

struct StringHashComputer {
  std::vector<long long> prefix_h1;
  std::vector<long long> prefix_h2;
  int str_effective_len = 0;

  StringHashComputer() = default;

  void build_for_string(const std::string& s) {
    str_effective_len = s.length();
    prefix_h1.assign(str_effective_len + 1, 0);
    prefix_h2.assign(str_effective_len + 1, 0);

    if (str_effective_len == 0) return;

    for (int i = 0; i < str_effective_len; ++i) {
      long long char_val = s[i] - 'a' + 1;
      prefix_h1[i + 1] = (prefix_h1[i] * G_P1 + char_val) % G_M1;
      prefix_h2[i + 1] = (prefix_h2[i] * G_P2 + char_val) % G_M2;
    }
  }

  HashPair get_hash_for_substring(int l_idx, int r_idx_inclusive) {
    if (l_idx > r_idx_inclusive || l_idx < 0 ||
        r_idx_inclusive >= str_effective_len || str_effective_len == 0) {
      return {0LL, 0LL};
    }
    int sub_len = r_idx_inclusive - l_idx + 1;

    long long h1_val = prefix_h1[r_idx_inclusive + 1];
    long long term1_to_sub = (prefix_h1[l_idx] * G_P1_POW[sub_len]) % G_M1;
    h1_val = (h1_val - term1_to_sub + G_M1) % G_M1;

    long long h2_val = prefix_h2[r_idx_inclusive + 1];
    long long term2_to_sub = (prefix_h2[l_idx] * G_P2_POW[sub_len]) % G_M2;
    h2_val = (h2_val - term2_to_sub + G_M2) % G_M2;

    return {h1_val, h2_val};
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  std::string p_str, t_str;
  std::cin >> p_str >> t_str;

  int p_len = p_str.length();
  int t_len = t_str.length();

  if (t_len < p_len) {
    std::cout << 0 << std::endl;
    return 0;
  }

  precompute_hashing_globals(std::max(t_len, 2 * p_len), 257, 1000000007, 263,
                             1000000009);

  std::map<HashPair, int> pattern_shift_hash_counts;
  StringHashComputer p_double_hasher;

  std::string p_double_str = p_str + p_str;
  p_double_hasher.build_for_string(p_double_str);

  for (int i = 0; i < p_len; ++i) {
    pattern_shift_hash_counts[p_double_hasher.get_hash_for_substring(
        i, i + p_len - 1)]++;
  }

  long long total_occurrences = 0;
  StringHashComputer t_hasher;
  t_hasher.build_for_string(t_str);

  for (int i = 0; i <= t_len - p_len; ++i) {
    HashPair current_t_hash = t_hasher.get_hash_for_substring(i, i + p_len - 1);

    auto it = pattern_shift_hash_counts.find(current_t_hash);
    if (it != pattern_shift_hash_counts.end()) {
      total_occurrences += it->second;
    }
  }

  std::cout << total_occurrences;
}