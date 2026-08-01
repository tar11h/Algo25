#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using std::max;
using std::min;
using std::pair;
using std::vector;

class MaximumBottleneckPathFinder
{
public:
    struct Edge
    {
        int u, v, weight;
        Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
    };

    struct DisjointSetUnion
    {
        vector<int> parent, rank;

        DisjointSetUnion(int n) : parent(n + 1), rank(n + 1)
        {
            for (int i = 1; i <= n; ++i)
            {
                parent[i] = i;
            }
        }

        int find(int u)
        {
            return parent[u] == u ? u : parent[u] = find(parent[u]);
        }

        void unite(int u, int v)
        {
            u = find(u);
            v = find(v);
            if (u == v)
                return;
            if (rank[u] < rank[v])
            {
                std::swap(u, v);
            }
            parent[v] = u;
            if (rank[u] == rank[v])
            {
                ++rank[u];
            }
        }
    };

    vector<vector<pair<int, int>>> mst_adjacency;
    vector<vector<int>> bottleneck_values;
    int num_nodes;

    void dfs(int current, int parent, int current_min, vector<int> &min_path)
    {
        for (const auto &[neighbor, weight] : mst_adjacency[current])
        {
            if (neighbor == parent)
                continue;
            min_path[neighbor] = min(current_min, weight);
            dfs(neighbor, current, min_path[neighbor], min_path);
        }
    }

public:
    MaximumBottleneckPathFinder(int N) : num_nodes(N),
                                         mst_adjacency(N + 1),
                                         bottleneck_values(N + 1, vector<int>(N + 1, -1)) {}

    void build_mst(const vector<Edge> &edges)
    {
        vector<Edge> sorted_edges = edges;
        std::sort(sorted_edges.begin(), sorted_edges.end(),
                  [](const Edge &a, const Edge &b)
                  { return a.weight > b.weight; });

        DisjointSetUnion dsu(num_nodes);
        for (const auto &edge : sorted_edges)
        {
            if (dsu.find(edge.u) != dsu.find(edge.v))
            {
                dsu.unite(edge.u, edge.v);
                mst_adjacency[edge.u].emplace_back(edge.v, edge.weight);
                mst_adjacency[edge.v].emplace_back(edge.u, edge.weight);
            }
        }
    }

    void precompute_bottlenecks()
    {
        for (int u = 1; u <= num_nodes; ++u)
        {
            vector<int> min_path(num_nodes + 1, INT_MAX);
            min_path[u] = INT_MAX;
            dfs(u, -1, INT_MAX, min_path);
            for (int v = 1; v <= num_nodes; ++v)
            {
                bottleneck_values[u][v] = min_path[v];
            }
        }
    }

    int query(int u, int v) const
    {
        return bottleneck_values[u][v];
    }
};

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    int M;
    int K;
    std::cin >> N >> M >> K;

    vector<MaximumBottleneckPathFinder::Edge> edges;
    edges.reserve(M);
    for (int i = 0; i < M; ++i)
    {
        int u, v, w;
        std::cin >> u >> v >> w;
        edges.emplace_back(u, v, w);
    }

    MaximumBottleneckPathFinder finder(N);
    finder.build_mst(edges);
    finder.precompute_bottlenecks();

    for (int i = 0; i < K; ++i)
    {
        int u, v;
        std::cin >> u >> v;
        std::cout << finder.query(u, v) << '\n';
    }
}