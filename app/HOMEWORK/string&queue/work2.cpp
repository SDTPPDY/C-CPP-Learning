#include <iostream>
using namespace std;

template <typename T>
class Queue {
  private:
    struct Node {
        T value;
        Node* next;
    };

    Node* head;     // 队头
    Node* tail;     // 队尾
    Node* freeList; // 空闲节点池
    int sz;

    Node* allocNode() {
        if (freeList) {
            Node* n = freeList;
            freeList = freeList->next;
            return n;
        }
        return new Node;
    }

    void recycle(Node* n) {
        n->next = freeList;
        freeList = n;
    }

  public:
    Queue() : head(nullptr), tail(nullptr), freeList(nullptr), sz(0) {}

    ~Queue() {
        while (head) {
            Node* n = head;
            head = head->next;
            delete n;
        }
        while (freeList) {
            Node* n = freeList;
            freeList = freeList->next;
            delete n;
        }
    }

    void push(const T& value) {
        Node* n = allocNode();
        n->value = value;
        n->next = nullptr;
        if (tail)
            tail->next = n;
        else
            head = n;
        tail = n;
        ++sz;
    }

    void pop() {
        Node* n = head;
        head = head->next;
        if (!head)
            tail = nullptr;
        recycle(n);
        --sz;
    }

    T front() const {
        return head->value;
    }

    int size() const { return sz; }
    bool empty() const { return sz == 0; }
};