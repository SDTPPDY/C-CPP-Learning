#include <iostream>
#include <stack>
#include <vector>
using namespace std;

vector<int> topoSort(vector<vector<int>>& g) {
    int n = g.size();
    vector<int> indeg(n, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (g[i][j])
                indeg[j]++;

    vector<int> outer;
    stack<int> sk;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0)
            sk.push(i);

    while (!sk.empty()) {
        int u = sk.top();
        sk.pop();
        outer.push_back(u);

        for (int i = 0; i < n; ++i)
            if (g[u][i] && --indeg[i] == 0)
                sk.push(i);
    }

    return outer.size() == n ? outer : vector<int>{};
}

vector<int> buildG(vector<vector<int>> gin) {
    int n = gin.size();
    vector<vector<int>> g(n, vector<int>(n, 0));
    for (auto& p : gin)
        g[p[1]][p[0]] = 1;
}