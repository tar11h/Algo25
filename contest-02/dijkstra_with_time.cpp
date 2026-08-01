#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <tuple>

using ll = long long;

struct Edge {
    int to;
    ll cost;
    ll time;
    int GetTarget() const { return to; }
    ll GetCost() const { return cost; }
    ll GetTime() const { return time; }
};

class Graph {
private:
    std::vector<std::vector<Edge>> adj;

public:
    Graph(size_t n) : adj(n + 1) {}

    void AddEdge(int from, int to, ll cost, ll time) {
        adj[from].push_back({to, cost, time});
        adj[to].push_back({from, cost, time});
    }

    const std::vector<Edge>& GetOutgoingEdges(int vertex) const {
        return adj[vertex];
    }

    std::pair<ll, std::vector<int>> FindPath(int start, int target, ll maxTime) {
        const ll INF = std::numeric_limits<ll>::max();
        std::vector<std::vector<ll>> dp(adj.size(), std::vector<ll>(maxTime + 1, INF));
        std::vector<std::vector<int>> prev(adj.size(), std::vector<int>(maxTime + 1, -1));

        using State = std::tuple<ll, int, ll>;
        std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

        dp[start][0] = 0;
        pq.push(std::make_tuple(0, start, 0));

        while (!pq.empty()) {
            ll cost = std::get<0>(pq.top());
            int u = std::get<1>(pq.top());
            ll time = std::get<2>(pq.top());
            pq.pop();

            if (cost > dp[u][time]) continue;

            for (const Edge& e : GetOutgoingEdges(u)) {
                int v = e.GetTarget();
                ll newTime = time + e.GetTime();
                ll newCost = cost + e.GetCost();

                if (newTime <= maxTime && newCost < dp[v][newTime]) {
                    dp[v][newTime] = newCost;
                    prev[v][newTime] = u;
                    pq.push(std::make_tuple(newCost, v, newTime));
                }
            }
        }

        ll minCost = INF;
        int bestTime = -1;
        for (int t = 0; t <= maxTime; ++t) {
            if (dp[target][t] < minCost) {
                minCost = dp[target][t];
                bestTime = t;
            }
        }

        if (minCost == INF) return {-1, {}};

        std::vector<int> path;
        int current = target;
        ll currentTime = bestTime;
        while (current != -1) {
            path.push_back(current);
            int next = prev[current][currentTime];
            if (next == -1) break;
            for (const Edge& e : GetOutgoingEdges(current)) {
                if (e.GetTarget() == next && currentTime - e.GetTime() >= 0 &&
                    dp[next][currentTime - e.GetTime()] + e.GetCost() == dp[current][currentTime]) {
                    currentTime -= e.GetTime();
                    break;
                }
            }
            current = next;
        }
        std::reverse(path.begin(), path.end());

        return {minCost, path};
    }
};

int main() {
    int n;
    int m;
    ll t;
    std::cin >> n >> m >> t;

    Graph graph(n);
    for (int i = 0; i < m; ++i) {
        int a;
        int b;
        ll p;
        ll ti;
        std::cin >> a >> b >> p >> ti;
        graph.AddEdge(a, b, p, ti);
    }

    auto [minCost, path] = graph.FindPath(1, n, t);

    if (minCost == -1) {
        std::cout << -1 << '\n';
    } else {
        std::cout << minCost << '\n';
        std::cout << path.size() << '\n';
        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << path[i];
            if (i < path.size() - 1) std::cout << " ";
        }
        std::cout << '\n';
    }
}