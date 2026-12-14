#include <iostream>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
};

TreeNode* minNode(TreeNode* root) {
    if (!root)
        return nullptr; // 空树
    while (root->left)
        root = root->left;
    return root;
}

TreeNode* maxNode(TreeNode* root) {
    if (!root)
        return nullptr;
    while (root->right)
        root = root->right;
    return root;
}