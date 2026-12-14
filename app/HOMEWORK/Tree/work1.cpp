#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

struct TreeNode {
    char val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(char x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(char x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

int post_idx;
unordered_map<char, int> idx_map;

TreeNode* helper(int inL, int inR, vector<char>& postorder) {
    if (inL > inR) {
        return nullptr;
    }

    char val = postorder[post_idx];
    TreeNode* root = new TreeNode(val);

    int index = idx_map[val];

    post_idx--;
    root->right = helper(index + 1, inR, postorder);
    root->left = helper(inL, index - 1, postorder);
    return root;
}

TreeNode* buildTree(vector<char>& inorder, vector<char>& postorder) {
    post_idx = (int)postorder.size() - 1;
    int idx = 0;
    for (auto& val : inorder) {
        idx_map[val] = idx++;
    }
    return helper(0, (int)inorder.size() - 1, postorder);
}

void preOrder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->val;
    preOrder(root->left);
    preOrder(root->right);
}

int main() {
    string inorder;
    string postorder;
    cin >> inorder >> postorder;

    vector<char> inO;
    vector<char> postO;
    for (auto& val : inorder) {
        inO.push_back(val);
    }

    for (auto& val : postorder) {
        postO.push_back(val);
    }

    TreeNode* root = buildTree(inO, postO);
    preOrder(root);
}