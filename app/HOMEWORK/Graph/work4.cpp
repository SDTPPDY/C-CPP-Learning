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

void printPath(vector<pair<int, int>>& dis, int s, int t, const char* name[]) {
    vector<int> path;
    for (int cur = t; cur != s; cur = dis[cur].first) // 顺着前驱往回走
        path.push_back(cur);
    path.push_back(s);

    for (int i = path.size() - 1; i >= 0; --i) { // 倒序打印
        cout << name[path[i]];
        if (i > 0)
            cout << " -> ";
    }
}

int main() {
    vector<vector<pair<int, int>>> graph = {
        {{1, 8}},
        {{0, 10}, {2, 5}},
        {{0, 4}, {3, 4}},
        {{2, 3}, {1, 7}}};
    const char* name[4] = {"a", "b", "c", "d"};

    auto dis = Dijstra(graph, 0);

    for (int i = 0; i < 4; i++) {
        cout << "a->" << name[i] << " = " << dis[i].second << "    路径: ";
        printPath(dis, 0, i, name);
        cout << "\n";
    }
}
