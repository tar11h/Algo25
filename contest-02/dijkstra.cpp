#include <iostream>
#include <vector>
#include <queue>
#include <span>
#include <limits>

using ll = long long;

template<typename VertexT>
struct Edge {
    VertexT from;
    VertexT to;
    ll weight;

    VertexT GetTarget() const { return to; }
    VertexT GetSource() const { return from; }
    ll GetWeight() const { return weight; }
};

template<typename VertexT, typename EdgeT>
class Graph {
public:
    using VertexType = VertexT;
    using EdgeType = EdgeT;

    virtual ~Graph() = default;
    virtual size_t GetVertexCount() const = 0;
    virtual size_t GetEdgeCount() const = 0;
    virtual std::span<const EdgeType> GetOutgoingEdges(const VertexType& vertex) const = 0;
};

template<typename VertexT, typename EdgeT>
class AdjListGraph : public Graph<VertexT, EdgeT> {
public:
    using VertexType = VertexT;
    using EdgeType = EdgeT;

    AdjListGraph(size_t numVertices) : adjList(numVertices), edgeCount(0) {}

    void AddEdge(const VertexT& fromVertex, const VertexT& toVertex, ll edgeWeight) {
        adjList[fromVertex].push_back({fromVertex, toVertex, edgeWeight});
        ++edgeCount;
    }

    size_t GetVertexCount() const override { return adjList.size(); }
    size_t GetEdgeCount() const override { return edgeCount; }
    std::span<const EdgeType> GetOutgoingEdges(const VertexType& vertex) const override {
        return std::span<const EdgeType>(adjList[vertex]);
    }
private:
    std::vector<std::vector<EdgeT>> adjList;
    size_t edgeCount;    
};

template<typename GraphT>
std::vector<ll> Dijkstra(const GraphT& graph, const typename GraphT::VertexType& startVertex) {
    using VertexT = typename GraphT::VertexType;
    using EdgeT = typename GraphT::EdgeType;

    std::vector<ll> distances(graph.GetVertexCount(), 2009000999);
    std::priority_queue<std::pair<ll, VertexT>, std::vector<std::pair<ll, VertexT>>, std::greater<>> priorityQueue;

    distances[startVertex] = 0;
    priorityQueue.push({0, startVertex});

    while (!priorityQueue.empty()) {
        ll currentDistance = priorityQueue.top().first;
        VertexT currentVertex = priorityQueue.top().second;
        priorityQueue.pop();

        if (currentDistance > distances[currentVertex]) continue;

        for (const EdgeT& edge : graph.GetOutgoingEdges(currentVertex)) {
            VertexT nextVertex = edge.GetTarget();
            ll edgeWeight = edge.GetWeight();
            if (distances[currentVertex] + edgeWeight < distances[nextVertex]) {
                distances[nextVertex] = distances[currentVertex] + edgeWeight;
                priorityQueue.push({distances[nextVertex], nextVertex});
            }
        }
    }

    return distances;
}

int main() {
    int numMaps;
    std::cin >> numMaps;

    for (int mapIndex = 0; mapIndex < numMaps; ++mapIndex) {
        int numRooms;
        int numCorridors;
        std::cin >> numRooms >> numCorridors;

        AdjListGraph<int, Edge<int>> graph(numRooms);
        for (int corrIndex = 0; corrIndex < numCorridors; ++corrIndex) {
            int vertex1;
            int vertex2;
            ll edgeWeight;
            std::cin >> vertex1 >> vertex2 >> edgeWeight;
            graph.AddEdge(vertex1, vertex2, edgeWeight);
            graph.AddEdge(vertex2, vertex1, edgeWeight);
        }

        int startVertex;
        std::cin >> startVertex;

        auto distances = Dijkstra(graph, startVertex);

        for (int roomIndex = 0; roomIndex < numRooms; ++roomIndex) {
                std::cout << distances[roomIndex] << " ";
        }
    }
}