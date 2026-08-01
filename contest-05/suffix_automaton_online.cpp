#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>

char to_lower_char_simple(char c) {
  if (c >= 'A' && c <= 'Z') {
    return c - 'A' + 'a';
  }
  return c;
}

const int ALPHABET_SIZE = 26;

struct SuffixAutomaton {
  struct State {
    int len, link;
    std::array<int, ALPHABET_SIZE> next;

    State(int l = 0, int lk = -1) : len(l), link(lk) { next.fill(-1); }
  };

  std::vector<State> st;
  int sz;
  int last;

  SuffixAutomaton(int max_s_len) {
    st.resize(2 * max_s_len + 5);
    init();
  }

  void init() {
    st[0] = State(0, -1);
    sz = 1;
    last = 0;
  }

  void extend(char char_orig) {
    char c = to_lower_char_simple(char_orig);
    if (c < 'a' || c > 'z') {
      return;
    }
    int c_idx = c - 'a';

    int cur = sz++;
    st[cur] = State(st[last].len + 1);

    int p = last;
    while (p != -1 && st[p].next[c_idx] == -1) {
      st[p].next[c_idx] = cur;
      p = st[p].link;
    }

    if (p == -1) {
      st[cur].link = 0;
    } else {
      int q = st[p].next[c_idx];
      if (st[q].len == st[p].len + 1) {
        st[cur].link = q;
      } else {
        int clone = sz++;
        st[clone] = State(st[p].len + 1);
        st[clone].next = st[q].next;
        st[clone].link = st[q].link;

        while (p != -1 && st[p].next[c_idx] == q) {
          st[p].next[c_idx] = clone;
          p = st[p].link;
        }
        st[q].link = clone;
        st[cur].link = clone;
      }
    }
    last = cur;
  }

  bool query(const std::string& word_orig) {
    int current_state = 0;
    for (char char_o : word_orig) {
      char c = to_lower_char_simple(char_o);
      if (c < 'a' || c > 'z') {
        return false;
      }
      int c_idx = c - 'a';

      if (st[current_state].next[c_idx] == -1) {
        return false;
      }
      current_state = st[current_state].next[c_idx];
    }
    return true;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  SuffixAutomaton sa(100005);

  char type_char;
  std::string argument_str;

  while (std::cin >> type_char >> argument_str) {
    if (type_char == 'A') {
      for (char ch : argument_str) {
        sa.extend(ch);
      }
    } else if (type_char == '?') {
      if (sa.query(argument_str)) {
        std::cout << "YES\n";
      } else {
        std::cout << "NO\n";
      }
    }
  }
}