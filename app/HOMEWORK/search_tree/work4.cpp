#include <iostream>
using namespace std;

struct TreeNode {
    int val;
    int bf;
    TreeNode* left;
    TreeNode* right;

    TreeNode() : val(0), bf(0), left(nullptr), right(nullptr) {}
};

int heigh(TreeNode* root) {
    if (!root)
        return 0;
    if (root->bf > 0)
        return 1 + heigh(root->left);
    return 1 + heigh(root->right);
}