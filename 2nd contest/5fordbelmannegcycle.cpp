#include <iostream>
#include <vector>
#include <climits>

using ll = long long;

struct Edge {
    int from;
    int to;
    ll weight;
};

void FordBelman(const std::vector<Edge>& edges, int n, std::vector<int>& cycle) {
    std::vector<ll> dist(n, INT_MAX);
    std::vector<int> parent(n, -1);
    int cycle_start = -1;

    for (int k = 0; k < n && cycle_start == -1; ++k) {
        if (dist[k] == INT_MAX) {
            dist[k] = 0;
            for (int i = 0; i < n; ++i) {
                cycle_start = -1;
                for (const Edge& e : edges) {
                    if (dist[e.from] < INT_MAX && dist[e.from] + e.weight < dist[e.to]) {
                        dist[e.to] = dist[e.from] + e.weight;
                        parent[e.to] = e.from;
                        cycle_start = e.from;
                    }
                }
            }
        }
    }

    if (cycle_start != -1) {
        int v = cycle_start;
        for (int i = 0; i < n; ++i) {
            v = parent[v];
        }
        int cycle_end = v;
        cycle.push_back(v);
        v = parent[v];
        while (v != cycle_end) {
            cycle.push_back(v);
            v = parent[v];
        }
        cycle.push_back(cycle_end);
    }
}

int main() {
    int n;
    std::cin >> n;
    std::vector<Edge> edges;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int w;
            std::cin >> w;
            if (w < 100000) {
                edges.push_back({i, j, w});
            }
        }
    }

    std::vector<int> cycle;
    FordBelman(edges, n, cycle);

    if (!cycle.empty()) {
        std::cout << "YES\n" << cycle.size() << '\n';
        for (int i = cycle.size() - 1; i >= 0; --i) {
            std::cout << cycle[i] + 1 << " ";
        }
        std::cout << '\n';
    } else {
        std::cout << "NO\n";
    }
}