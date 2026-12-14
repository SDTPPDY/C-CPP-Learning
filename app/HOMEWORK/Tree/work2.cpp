TreeNode* LCA(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (root == nullptr || root == p || root == q) {
        return root;
    }

    TreeNode* left = LCA(root->left, p, q);
    TreeNode* right = LCA(root->right, p, q);

    if (left && right) {
        return root; // p、q 分居两侧，root 就是 LCA
    }
    return left ? left : right; // 都在同一边
}