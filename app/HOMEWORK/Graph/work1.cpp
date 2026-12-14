#include <iostream>
#include <vector>
using namespace std;

// 图用邻接表表示
#define NO_EDGE -1

struct edgeNode {
    int vertex; // 当前边的编号
    int weight;
    edgeNode* next;
    edgeNode(int v, int w) : vertex(v), weight(w), next(nullptr) {}
};

struct vertexNode {
    int vertex;
    edgeNode* head;
    vertexNode(int v) : vertex(v), head(nullptr) {}
};

vector<vector<int>> ALtoAM(vector<vertexNode*>& ALgraph) {
    int vertices = ALgraph.size();
    vector<vector<int>> AMgraph(vertices, vector<int>(vertices, NO_EDGE));
    for (int i = 0; i < vertices; ++i) {
        edgeNode* curr = ALgraph[i]->head;
        while (curr) {
            AMgraph[i][curr->vertex] = curr->weight;
            curr = curr->next;
        }
    }
    return AMgraph;
}
