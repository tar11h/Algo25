#include <cmath>
#include <iostream>
#include <vector>

std::vector<std::vector<int>> adj;
std::vector<std::vector<int>> up;
std::vector<int> depth;
int LOG;

void DFS(int vtx, int parent) {
    up[vtx][0] = parent;
    for(int i = 1; i <= LOG; ++i) {
        up[vtx][i] = up[up[vtx][i - 1]][i - 1];
    }
    for (int vt : adj[vtx]) {
        if (vt != parent) {
            depth[vt] = depth[vtx] + 1;
            DFS(vt, vtx);
        }
    }
}

int LCA(int utx, int vtx) {
    if (depth[utx] < depth[vtx]) {
        std::swap(utx, vtx);
    }

    for(int k = LOG; k >= 0; --k) {
        if (depth[utx] - (1 << k) >= depth[vtx]) {
            utx = up[utx][k];
        }
    }

    if(utx == vtx) {
        return utx;
    }

    for (int k = LOG; k >= 0; --k) {
        if (up[utx][k] != up[vtx][k]) {
            utx = up[utx][k];
            vtx = up[vtx][k];
        }
    }
    return up[utx][0];
}

int main() {
    int vertex;
    std::cin >> vertex;

    adj.resize(vertex + 1);
    for(int i = 0; i < vertex - 1; ++i) {
        int utx;
        int vtx;
        std::cin >> utx >> vtx;
        adj[utx].push_back(vtx);
        adj[vtx].push_back(utx);
    }

    LOG = ceil(log2(vertex));
    up.assign(vertex + 1, std::vector<int>(LOG + 1));
    depth.resize(vertex + 1);

    DFS(1, 1);

    int count;
    std::cin >> count;
    while(count--) {
        int utx;
        int vtx;
        std::cin >> utx >> vtx;
        int ancestor = LCA(utx, vtx);
        int distance = depth[utx] + depth[vtx] - 2 * depth[ancestor];
        std::cout << distance << '\n';
    }
}