#include <iostream>
#include <vector>
#include <cmath>

const int MAXN = 1e5 + 5;
const int LOG = 17;

std::vector<int> adj[MAXN];
int parent[MAXN][LOG];
int depth[MAXN];

void dfs(int u, int p) {
    parent[u][0] = p;
    for (int i = 1; i < LOG; ++i) {
        parent[u][i] = parent[parent[u][i-1]][i-1];
    }
    for (int v : adj[u]) {
        if (v != p) {
            depth[v] = depth[u] + 1;
            dfs(v, u);
        }
    }
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) std::swap(u, v);
    for (int i = LOG-1; i >= 0; --i) {
        if (depth[u] - (1 << i) >= depth[v]) {
            u = parent[u][i];
        }
    }
    if (u == v) return u;
    for (int i = LOG-1; i >= 0; --i) {
        if (parent[u][i] != parent[v][i]) {
            u = parent[u][i];
            v = parent[v][i];
        }
    }
    return parent[u][0];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    int m;
    std::cin >> n >> m;

    for (int i = 1; i < n; ++i) {
        int p;
        std::cin >> p;
        adj[p].push_back(i);
    }

    depth[0] = 0;
    dfs(0, 0);

    int a1;
    int a2;
    int x;
    int y;
    int z;
    std::cin >> a1 >> a2 >> x >> y >> z;

    long long total = 0;
    int last_lca = 0;
    int current_a1 = a1, current_a2 = a2;

    for (int i = 0; i < m; ++i) {
        int u = (i == 0) ? current_a1 : (current_a1 + last_lca) % n;
        int v = (i == 0) ? current_a2 : current_a2;
        
        u = (u % n + n) % n;
        v = (v % n + n) % n;
        
        last_lca = lca(u, v);
        total += last_lca;

        int new_a1 = (static_cast<long long>(x) * current_a1 + 
                      static_cast<long long>(y) * current_a2 + z) % n;
        int new_a2 = (static_cast<long long>(x) * current_a2 + 
                      static_cast<long long>(y) * new_a1 + z) % n;
        current_a1 = new_a1;
        current_a2 = new_a2;
    }

    std::cout << total << '\n';
}