#include <algorithm>
#include <iostream>
#include <vector>

struct Edge {
    int start;
    int end;
    int weight;
    bool operator<(Edge const& other) {
        return weight < other.weight;
    }
};

struct DSU {
    std::vector<int> parent;
    std::vector<int> rank;

    DSU(int num) : parent(num + 1), rank(num + 1, 0) {
        for (int i = 1; i <= num; ++i) {
            parent[i] = i;
        }
    }

    int FindSet(int vertex) {
        if (vertex == parent[vertex]) {
            return vertex;
        }
        return parent[vertex] = FindSet(parent[vertex]);
    }
    
    bool UnionSets(int vtx, int utx) {
        vtx = FindSet(vtx);
        utx = FindSet(utx);

        if (vtx == utx) {
            return false;
        }

        if (rank[vtx] < rank[utx]) {
            std::swap(vtx, utx);
        }
        parent[utx] = vtx;
        if(rank[vtx] == rank[utx]) {
            ++rank[vtx];
        }
        return true;
    }
};

int main() {
    int vertex;
    int edge_count;

    std::cin >> vertex >> edge_count;

    std::vector<Edge> edges(edge_count);

    for(int i = 0; i < edge_count; ++i) {
        std::cin >> edges[i].start >> edges[i].end >> edges[i].weight;
    }

    std::sort(edges.begin(), edges.end());

    DSU dsu(vertex);
    long long total = 0;

    for (Edge edg : edges) {
        if (dsu.UnionSets(edg.start, edg.end)) {
            total += edg.weight;
        }
    }

    std::cout << total;
}
