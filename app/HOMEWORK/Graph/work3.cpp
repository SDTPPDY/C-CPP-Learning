#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int find(vector<int>& parent, int idx) {
    while (parent[idx] != -1)
        idx = parent[idx];
    return idx;
}

class cmp {
  public:
    bool operator()(vector<int> a, vector<int> b) {
        return a[2] > b[2];
    }
};

int Kruskal(vector<vector<int>> gph, int n) {
    vector<int> parent(n, -1);
    priority_queue<vector<int>, vector<vector<int>>, cmp> qp;

    for (const auto& v : gph)
        qp.push(v);

    int total = 0;
    int cnt = 0;
    while (!qp.empty()) {
        vector<int> curr = qp.top();
        qp.pop();

        int a = curr[0];
        int b = curr[1];
        int w = curr[2];

        int pa = find(parent, a);
        int pb = find(parent, b);

        if (pa == pb)
            continue;
        parent[pb] = pa;
        total += w;
        cnt++;
    }

    return cnt == n - 1 ? total : -1;
}

// 把邻接表转化成边表，更适合Kruskal
vector<vector<int>> toEdges(vector<vector<pair<int,int>>>& adj) {
    vector<vector<int>> edges;
    for (int u = 0; u < adj.size(); ++u)
        for (int i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i].first;
            int w = adj[u][i].second;
            if (u < v) edges.push_back({u, v, w});
        }
    return edges;
}

int main() {
    const char* name[] = {"XA", "BJ", "TL", "WH", "JN", "CS", "QD", "NJ"};
    vector<vector<int>> gph = {{0, 1, 2}, {1, 2, 3}, {0, 3, 2}, {3, 1, 3}, {1, 4, 4}, {2, 4, 2}, {3, 5, 4}, {3, 6, 3}, {5, 6, 3}, {6, 4, 2}, {6, 7, 2}, {4, 7, 3}};

    int total = Kruskal(gph, 8);
    cout << total;
}