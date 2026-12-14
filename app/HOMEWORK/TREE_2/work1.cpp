int DeepTree(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    return 1 + max(DeepTree(root->left), DeepTree(root->right)); // 递归计算树的深度
}

bool isBalanced(TreeNode* root) {
    if (root == NULL)
        return 1;
    return (abs(DeepTree(root->left) - DeepTree(root->right)) <= 1) && isBalanced(root->left) && isBalanced(root->right); // 递归判断树是否平衡
}