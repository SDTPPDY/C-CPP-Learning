#include <iostream>
using namespace std;

struct node {
    char data;
    node* next;
};

bool solution(node* L) {
    if (L == nullptr || L->next == nullptr || L->next->next == nullptr)
        return 1;

    node* slow = L->next;
    node* fast = L->next;

    while (fast->next != nullptr && fast->next->next != nullptr) {
        fast = fast->next->next;
        slow = slow->next;
    }

    node* right = slow->next;
    node* prev = nullptr;
    node* next = nullptr;
    node* curr = right;

    while (curr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    right = prev;
    node* left = L->next;

    while (right != nullptr) {
        if (left->data != right->data)
            return 0;
        left = left->next;
        right = right->next;
    }

    return 1;
}
