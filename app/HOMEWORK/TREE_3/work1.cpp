#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct TreeNode {
    pair<int, string> val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(pair<int, string> p) : val(p), left(NULL), right(NULL) {}
    TreeNode(int weight) : val({weight, ""}), left(NULL), right(NULL) {}
};

struct cmp {
    bool operator()(TreeNode* a, TreeNode* b) {
        return a->val.first > b->val.first;
    }
};

TreeNode* buildHuffman(vector<pair<int, string>>& weight) {
    priority_queue<TreeNode*, vector<TreeNode*>, cmp> q;
    for (const auto& w : weight) {
        q.push(new TreeNode(w));
    }

    while (q.size() > 1) {
        TreeNode* left = q.top();
        q.pop();
        TreeNode* right = q.top();
        q.pop();
        TreeNode* parent = new TreeNode(left->val.first + right->val.first);
        parent->left = left;
        parent->right = right;
        q.push(parent);
    }

    return q.top();
}

vector<pair<string, string>> result;

void buildHC(TreeNode* root, string code = "") {
    if (!root)
        return;

    if (!root->left && !root->right) {
        result.push_back({root->val.second, code});
        return;
    }

    buildHC(root->left, code + "0");
    buildHC(root->right, code + "1");
}
