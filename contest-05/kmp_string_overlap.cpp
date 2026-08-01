#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

std::vector<int> compute_lps_array(const std::string& pattern) {
  int m = pattern.length();
  if (m == 0) {
    return {};
  }
  std::vector<int> lps(m, 0);
  int length = 0;
  int i = 1;
  while (i < m) {
    if (pattern[i] == pattern[length]) {
      ++length;
      lps[i] = length;
      ++i;
    } else {
      if (length != 0) {
        length = lps[length - 1];
      } else {
        lps[i] = 0;
        ++i;
      }
    }
  }
  return lps;
}

int get_max_overlap_kmp_windowed(const std::vector<char>& text_s_chars,
                                 const std::string& pattern_t) {
  int n_full_text = text_s_chars.size();
  int m_pattern = pattern_t.length();

  if (n_full_text == 0 || m_pattern == 0) {
    return 0;
  }

  std::vector<int> lps = compute_lps_array(pattern_t);
  int text_scan_len = std::min(n_full_text, m_pattern);
  int text_scan_start_idx = n_full_text - text_scan_len;

  int j = 0;
  for (int i = 0; i < text_scan_len; ++i) {
    char current_text_char = text_s_chars[text_scan_start_idx + i];
    while (j > 0 && pattern_t[j] != current_text_char) {
      j = lps[j - 1];
    }
    if (pattern_t[j] == current_text_char) {
      j++;
    }
  }
  return j;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  int n_words;
  std::cin >> n_words;

  if (n_words == 0) {
    return 0;
  }

  std::vector<char> current_result_chars;
  std::string first_word;
  std::cin >> first_word;
  for (char ch : first_word) {
    current_result_chars.push_back(ch);
  }

  if (n_words == 1) {
    for (char ch : current_result_chars) {
      std::cout << ch;
    }
    std::cout << std::endl;
    return 0;
  }

  for (int i = 1; i < n_words; ++i) {
    std::string next_word;
    std::cin >> next_word;
    if (next_word.empty()) {
      continue;
    }

    int overlap_len =
        get_max_overlap_kmp_windowed(current_result_chars, next_word);

    for (int k = overlap_len; k < next_word.length(); ++k) {
      current_result_chars.push_back(next_word[k]);
    }
  }

  for (char ch : current_result_chars) {
    std::cout << ch;
  }
}