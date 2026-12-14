#include <iostream>
#include <queue>
#include <vector>
using namespace std;

#define INF INT_MAX

vector<pair<int, int>> Dijstra(vector<vector<pair<int, int>>>& graph, int idx) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> vis(graph.size(), 0);
    vector<pair<int, int>> dis(graph.size(), make_pair(INF, INF));

    dis[idx] = make_pair(idx, 0);

    pq.push({0, idx});
    int cnt = 0;
    while (!pq.empty()) {
        auto curr = pq.top();
        pq.pop();

        int v = curr.second;
        int w = curr.first;

        if (vis[v])
            continue;
        vis[v] = 1;

        for (const auto& e : graph[v]) {
            int _v = e.first;
            int _w = e.second;

            if (dis[_v].second > w + _w)
                dis[_v] = make_pair(v, w + _w);

            pq.push({w + _w, _v});
        }
    }

    return dis;
}