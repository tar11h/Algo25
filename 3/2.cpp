#include <iostream>
#include <vector>
#include <string>
#include <utility>

class DSU {
private:
    std::vector<int> parent;
    std::vector<int> rank;

public:
    DSU(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            parent[i] = i;
        }
    }
    
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    
    void unite(int x, int y) {
        int root_x = find(x);
        int root_y = find(y);
        if (root_x == root_y) return;
        
        if (rank[root_x] < rank[root_y]) {
            std::swap(root_x, root_y);
        }
        parent[root_y] = root_x;
        if (rank[root_x] == rank[root_y]) {
            rank[root_x]++;
        }
    }
    
    bool same_component(int x, int y) {
        return find(x) == find(y);
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n;
    int m;
    int k;
    std::cin >> n >> m >> k;
    
    std::vector<std::pair<int, int>> edges(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> edges[i].first >> edges[i].second;
    }
    
    std::vector<std::pair<std::string, std::pair<int, int>>> operations(k);
    for (int i = 0; i < k; ++i) {
        std::string op;
        int u, v;
        std::cin >> op >> u >> v;
        operations[i] = {op, {u, v}};
    }
    
    std::vector<std::string> answers;
    
    DSU dsu(n);
    
    for (int i = k - 1; i >= 0; --i) {
        std::string op = operations[i].first;
        int u = operations[i].second.first;
        int v = operations[i].second.second;
        
        if (op == "cut") {
            dsu.unite(u, v);
        } else if (op == "ask") {
            if (dsu.same_component(u, v)) {
                answers.push_back("YES");
            } else {
                answers.push_back("NO");
            }
        }
    }
    
    for (int i = answers.size() - 1; i >= 0; --i) {
        std::cout << answers[i] << "\n";
    }
}