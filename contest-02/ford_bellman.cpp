#include <iostream>
#include <vector>
#include <limits>

using ll = long long;

struct Edge {
    int from;
    int to;
    ll weight;
};

class Graph {
public:
    Graph(int vertices, int edgesCount) : n(vertices) {
        edges.reserve(edgesCount);
    }

    void AddEdge(int from, int to, ll weight) {
        edges.push_back({from, to, weight});
    }

    std::vector<ll> FordBelman(int start) {
        const ll INF = 30000;
        std::vector<ll> dist(n + 1, INF);
        dist[start] = 0;

        for(int i = 1; i < n; ++i) {
            for(const Edge& e : edges) {
                int u = e.from;
                int v = e.to;
                ll w = e.weight;
                if(dist[u] != INF && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                }
            }
        }
        return dist;
    }

private:
    std::vector<Edge> edges;
    int n;    
};

int main() {
    int n;
    int m;
    std::cin >> n >> m;

    Graph graph(n, m);

    for(int i = 0; i < m; ++i) {
        int u;
        int v;
        ll w;
        std::cin >> u >> v >> w;
        graph.AddEdge(u, v, w);
    }

    std::vector<ll> distances = graph.FordBelman(1);

    for(int i = 1; i <= n; ++i) {
        std::cout << distances[i] << " ";
    }
}