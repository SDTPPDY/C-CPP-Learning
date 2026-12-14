int height(TreeNode* root) {
    if (root == nullptr)
        return 0;
    return height(root->left) + 1;
}
int countNodes(TreeNode* root) {
    if (root == nullptr)
        return 0;
    int left = height(root->left);
    int right = height(root->right);
    if (left == right) // 左子树是满二叉树
        return (int)pow(2, left) + countNodes(root->right);
    else // 左子树不是满二叉树
        return (int)pow(2, right) + countNodes(root->left);
}
