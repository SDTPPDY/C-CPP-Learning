#include <iostream>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode* preOrderKVal(TreeNode* root, int& k) {
    if (!root)
        return nullptr;

    if (k == 1)
        return root;

    TreeNode* leftResult = preOrderKVal(root->left, --k);
    if (leftResult)
        return leftResult;

    return preOrderKVal(root->right, k);
}