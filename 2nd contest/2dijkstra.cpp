#include <iostream>
#include <vector>
#include <queue>
#include <limits>

using ll = long long;

struct Edge {
    int to;
    ll weight;
    int GetTarget() const { return to; }
    ll GetWeight() const { return weight; }
};

class Graph {
private:
    std::vector<std::vector<Edge>> adj;

public:
    Graph(size_t n) : adj(n + 1) {}

    void AddEdge(int from, int to, ll weight) {
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
    }

    const std::vector<Edge>& GetOutgoingEdges(int vertex) const {
        return adj[vertex];
    }

    ll DijkstraWithVirus(int start, int target, const std::vector<int>& virusSources) {
        const ll INF = std::numeric_limits<ll>::max();
        std::vector<ll> playerDist(adj.size(), INF);
        std::vector<ll> virusDist(adj.size(), INF);
        std::priority_queue<std::pair<ll, int>, std::vector<std::pair<ll, int>>, std::greater<>> pq;

        playerDist[start] = 0;
        pq.push({0, start});

        for (int src : virusSources) {
            virusDist[src] = 0;
            pq.push({0, src});
        }

        while (!pq.empty()) {
            ll d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d == playerDist[u] && d < virusDist[u]) {
                if (u == target) return d;

                for (const Edge& e : GetOutgoingEdges(u)) {
                    int v = e.GetTarget();
                    ll w = e.GetWeight();
                    ll newDist = playerDist[u] + w;
                    if (newDist < virusDist[v] && newDist < playerDist[v]) {
                        playerDist[v] = newDist;
                        pq.push({newDist, v});
                    }
                }
            }

            else if (d == virusDist[u]) {
                for (const Edge& e : GetOutgoingEdges(u)) {
                    int v = e.GetTarget();
                    ll w = e.GetWeight();
                    ll newVirusDist = virusDist[u] + w;
                    if (newVirusDist < virusDist[v]) {
                        virusDist[v] = newVirusDist;
                        pq.push({newVirusDist, v});
                    }
                }
            }
        }

        return -1;
    }
};

int main() {
    int n;
    int m;
    int k;
    std::cin >> n >> m >> k;

    std::vector<int> virusSources(k);
    for (int i = 0; i < k; ++i) {
        std::cin >> virusSources[i];
    }

    Graph graph(n);
    for (int i = 0; i < m; ++i) {
        int x, y;
        ll l;
        std::cin >> x >> y >> l;
        graph.AddEdge(x, y, l);
    }

    int s;
    int t;
    std::cin >> s >> t;

    ll result = graph.DijkstraWithVirus(s, t, virusSources);
    std::cout << result << std::endl;
}