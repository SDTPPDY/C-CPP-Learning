#include <iostream>
using namespace std;

class myQueue {
  private:
    int Rear;
    int Front;
    int* data;
    int capacity;

  public:
    myQueue(int cap) {
        Rear = 0;
        Front = 0;
        data = new int[cap];
        capacity = cap;
    }

    void push(int val) {
        if ((Rear + 1) % capacity == Front) {
            cout << "False" << endl;
            return;
        }
        data[Rear] = val;
        Rear = (Rear + 1) % capacity;
    }

    int front() {
        if (Rear == Front) {
            cout << "False" << endl;
            return -1;
        }
        return data[Front];
    }

    int rear() {
        if (Rear == Front) {
            cout << "False" << endl;
            return -1;
        }
        return data[(Rear - 1 + capacity) % capacity];
    }

    int size() {
        return (Rear - Front + capacity) % capacity;
    }

    void pop() {
        if (this->size() == 0) {
            cout << "False" << endl;
            return;
        }
        Front = (Front + 1) % capacity;
    }

    int empty() {
        int Size = this->size();
        if (Size == 0)
            return 0;
        else if (Size == capacity - 1)
            return 1;
        else
            return -1;
    }
};