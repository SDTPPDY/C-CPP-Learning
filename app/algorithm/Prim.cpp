#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int Prim(vector<vector<pair<int, int>>>& graph) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<bool> vis(graph.size(), 0);

    pq.push({0, 0});
    int total = 0, cnt = 0;

    while (!pq.empty() && cnt < graph.size()) {
        auto it = pq.top();
        pq.pop();

        int v = it.second;
        int w = it.first;

        if (vis[v])
            continue;

        vis[v] = 1;
        ++cnt;
        total += w;

        for (int i = 0; i < graph[v].size(); ++i) {
            auto e = graph[v][i];
            if (!vis[e.first])
                pq.push({e.second, e.first});
        }
    }

    return cnt == graph.size() ? total : -1;
}