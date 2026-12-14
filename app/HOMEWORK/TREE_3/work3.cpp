#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

int countLeaves(Node* root) {
    if (!root)
        return 0;

    if (!root->left)
        return 1 + countLeaves(root->right);

    return countLeaves(root->left) + countLeaves(root->right);
}