#include <iostream>
#include <vector>

class DSU
{
private:
    std::vector<int> parent;
    std::vector<int> rank;
    std::vector<long long> friendliness;

public:
    DSU(int n)
    {
        parent.resize(n);
        rank.resize(n, 0);
        friendliness.resize(n, 0);
        for (int i = 0; i < n; ++i)
        {
            parent[i] = i;
        }
    }

    int find(int x)
    {
        if (parent[x] != x)
        {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y, int w)
    {
        int root_x = find(x);
        int root_y = find(y);

        if (root_x == root_y)
        {
            friendliness[root_x] += w;
            return;
        }

        if (rank[root_x] < rank[root_y])
        {
            std::swap(root_x, root_y);
        }
        parent[root_y] = root_x;
        friendliness[root_x] += friendliness[root_y] + w;
        if (rank[root_x] == rank[root_y])
        {
            rank[root_x]++;
        }
    }

    long long get_friendliness(int x)
    {
        return friendliness[find(x)];
    }
};

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    int q;
    std::cin >> n >> q;
    DSU dsu(n);

    for (int i = 0; i < q; ++i)
    {
        int type;
        std::cin >> type;
        if (type == 1)
        {
            int x, y, w;
            std::cin >> x >> y >> w;
            dsu.unite(x - 1, y - 1, w);
        }
        else if (type == 2)
        {
            int x;
            std::cin >> x;
            std::cout << dsu.get_friendliness(x - 1) << "\n";
        }
    }
}