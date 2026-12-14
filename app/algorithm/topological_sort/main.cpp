#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// Kahn 算法：反复取出入度为 0 的节点
// graph[u] 存 u 的所有后继；indeg[v] 是 v 当前的入度
// 返回值长度 == n 时是拓扑序；长度 < n 说明图中有环
vector<int> TopologicalSort(int n, const vector<vector<int>>& graph, vector<int> indeg) {
    queue<int> q;

    // 入度为 0 的节点没有任何前置依赖，全部入队
    for (int v = 1; v <= n; ++v) {
        if (indeg[v] == 0)
            q.push(v);
    }

    vector<int> order;
    order.reserve(n);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        // u 的前置都完成了，可以放进拓扑序
        order.push_back(u);

        // 删掉 u 的所有出边，后继入度减一
        for (int v : graph[u]) {
            --indeg[v];
            if (indeg[v] == 0)
                q.push(v);
        }
    }

    return order;
}

int main() {
    int n, m;
    if (!(cin >> n >> m))
        return 0;

    // 节点编号 1..n
    vector<vector<int>> graph(n + 1);
    vector<int> indeg(n + 1, 0);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        ++indeg[v];  // 边是 u -> v，所以入度加在 v 上
    }

    vector<int> order = TopologicalSort(n, graph, indeg);

    // 有环时，环上的点互相等待，永远进不了队列
    if ((int)order.size() != n) {
        cout << "有环，不存在拓扑序\n";
        return 0;
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0)
            cout << ' ';
        cout << order[i];
    }
    cout << '\n';

    return 0;
}
