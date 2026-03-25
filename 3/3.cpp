#include <iostream>
#include <vector>
#include <algorithm>

struct Edge {
    int u;
    int v;
    int cost;
    Edge(int u, int v, int cost) : u(u), v(v), cost(cost) {}
};

class DisjointSetUnion {
private:
    std::vector<int> parent;
    
public:
    DisjointSetUnion(int size) : parent(size) {
        for (int i = 0; i < size; ++i) {
            parent[i] = i;
        }
    }

    int find(int u) {
        if (parent[u] != u) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    }

    void unite(int u, int v) {
        int root_u = find(u);
        int root_v = find(v);
        if (root_u != root_v) {
            parent[root_v] = root_u;
        }
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int num_candidates;
    std::cin >> num_candidates;

    std::vector<std::vector<int>> meeting_costs(num_candidates, 
        std::vector<int>(num_candidates));
    for (int i = 0; i < num_candidates; ++i) {
        for (int j = 0; j < num_candidates; ++j) {
            std::cin >> meeting_costs[i][j];
        }
    }

    std::vector<int> seminar_costs(num_candidates);
    for (int i = 0; i < num_candidates; ++i) {
        std::cin >> seminar_costs[i];
    }

    std::vector<Edge> edges;
    edges.reserve(num_candidates * (num_candidates - 1) / 2 + num_candidates);

    for (int i = 0; i < num_candidates; ++i) {
        for (int j = i + 1; j < num_candidates; ++j) {
            edges.emplace_back(i, j, meeting_costs[i][j]);
        }
    }

    for (int i = 0; i < num_candidates; ++i) {
        edges.emplace_back(i, num_candidates, seminar_costs[i]);
    }

    std::sort(edges.begin(), edges.end(), 
        [](const Edge& a, const Edge& b) { return a.cost < b.cost; });

    DisjointSetUnion dsu(num_candidates + 1);
    int total_cost = 0;

    for (const auto& edge : edges) {
        if (dsu.find(edge.u) != dsu.find(edge.v)) {
            dsu.unite(edge.u, edge.v);
            total_cost += edge.cost;
        }
    }

    std::cout << total_cost << '\n';
}