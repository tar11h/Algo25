#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
const int LOG = 20;

vector<int> adj[MAXN];
int dist[MAXN];
vector<int> dag[MAXN];
int next_node[MAXN];
int c[MAXN];
int up[MAXN][LOG];
int f;

void bfs(int n, int start) {
    fill(dist, dist + n + 1, -1);
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}

void build_dag(int n) {
    for (int u = 1; u <= n; u++) {
        dag[u].clear();
        for (int v : adj[u]) {
            if (dist[u] == dist[v] + 1) {
                dag[u].push_back(v);
            }
        }
        next_node[u] = -1;
        if (dag[u].size() == 1) {
            next_node[u] = dag[u][0];
        }
    }
}

void compute_c(int n) {
    fill(c, c + n + 1, 0);
    for (int u = 1; u <= n; u++) {
        if (next_node[u] == -1) {
            c[u] = 0;
            continue;
        }
        if (c[u] == 0) {
            int cnt = 0;
            int current = u;
            while (next_node[current] != -1) {
                cnt++;
                current = next_node[current];
            }
            current = u;
            while (next_node[current] != -1) {
                c[current] = cnt;
                int next = next_node[current];
                cnt--;
                current = next;
            }
        }
    }
}

void precompute_binary_lifting(int n) {
    for (int u = 1; u <= n; u++) {
        up[u][0] = next_node[u];
        for (int k = 1; k < LOG; k++) {
            up[u][k] = up[u][k-1] != -1 ? up[up[u][k-1]][k-1] : -1;
        }
    }
}

int find_deepest_common(int a, int b) {
    vector<int> path_a, path_b;
    int u = a;
    while (u != -1) {
        path_a.push_back(u);
        u = next_node[u];
    }
    u = b;
    while (u != -1) {
        path_b.push_back(u);
        u = next_node[u];
    }
    reverse(path_a.begin(), path_a.end());
    reverse(path_b.begin(), path_b.end());
    
    int common = -1;
    int i = 0, j = 0;
    while (i < path_a.size() && j < path_b.size()) {
        if (path_a[i] == path_b[j]) {
            common = path_a[i];
            i++;
            j++;
        } else {
            break;
        }
    }
    return common;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m >> f;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bfs(n, f);
    build_dag(n);
    compute_c(n);
    precompute_binary_lifting(n);

    int q;
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        int z = find_deepest_common(a, b);
        cout << (z == -1 ? 0 : c[z]) << '\n';
    }

    return 0;
}