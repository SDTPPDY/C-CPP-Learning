#include <iostream>
#include <vector>
using namespace std;

struct TreeNode {
    static int count;
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
};

int TreeNode::count = 0;

TreeNode* help(TreeNode* curr) {
    TreeNode* ret = nullptr;
    if (!curr->left && !curr->right)
        delete curr;
    else if (!curr->left) {
        ret = curr->right;
        delete curr;
    }
    else {
        ret = curr->left;
        delete curr;
    }
    return ret;
}

TreeNode* deleteNode(TreeNode* root, int val) {
    if (!root)
        return root;

    TreeNode* curr = root;
    TreeNode* prev = nullptr;

    while (curr) {
        if (curr->val == val) {
            TreeNode::count--;
            if (curr->left && curr->right) { // 两个孩子
                TreeNode* parent = curr;
                TreeNode* temp = curr->right;
                while (temp->left) { // 右子树一路向左
                    parent = temp;
                    temp = temp->left;
                }
                curr->val = temp->val;

                if (parent->left == temp)
                    parent->left = help(temp);
                else
                    parent->right = help(temp);
            }
            else { // 叶子或者一个孩子
                if (!prev)
                    root = help(curr); // 删的是根
                else if (prev->left == curr)
                    prev->left = help(curr);
                else
                    prev->right = help(curr);
            }
            return root;
        }

        prev = curr; // 没匹配更新父节点
        if (val < curr->val)
            curr = curr->left;
        else
            curr = curr->right;
    }

    return root;
}