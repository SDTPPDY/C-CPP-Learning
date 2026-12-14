#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// 图用邻接表表示
#define NO_EDGE -1

struct edgeNode {
    int vertex;
    int weight;
    edgeNode* next;
    edgeNode(int v, int w) : vertex(v), weight(w), next(nullptr) {}
};

struct vertexNode {
    int vertex;
    edgeNode* head;
    vertexNode(int v) : vertex(v), head(nullptr) {}
};

bool isTree(vector<vertexNode*>& ALgraph) {
    int vertices = ALgraph.size();
    if (vertices == 0)
        return 0;

    queue<int> q;
    vector<bool> visited(vertices, 0);
    q.push(0);
    visited[0] = 1;

    int cnt = 0;
    int sum = 0;

    // BFS 遍历图
    while (!q.empty()) {
        int u = q.front();
        cnt++;
        q.pop();
        edgeNode* curr = ALgraph[u]->head;

        while (curr) {
            int v = curr->vertex;
            if (v >= u)
                ++sum;
            if (!visited[v]) {
                visited[v] = 1;
                q.push(v);
            }
            curr = curr->next;
        }
    }

    return cnt == vertices && sum == vertices - 1;
}