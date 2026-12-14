#include <iostream>
using namespace std;

template <typename T>
class stack {
  private:
    T* data;
    int Size;
    int capacity;
    int s1_top;
    int s2_top;

    void double_capacity() {
        int newCapacity = capacity * 2;
        T* newData = new T[newCapacity];

        for (int i = 0; i <= s1_top; ++i) {
            newData[i] = data[i];
        }

        for (int i = capacity - 1, j = newCapacity - 1; i >= s2_top; --i, --j) {
            newData[j] = data[i];
        }

        delete[] data;
        data = newData;
        s2_top += (newCapacity - capacity);
        capacity = newCapacity;
    }

  public:
    stack(int maxSize = 100) : Size(0), capacity(maxSize) {
        data = new T[capacity];
        s1_top = -1;
        s2_top = capacity;
    }
    ~stack() {
        delete[] data;
    }

    void push_s1(T value) {
        if (s1_top + 1 == s2_top) 
            double_capacity();
        data[++s1_top] = value;
        Size++;
    }

    void push_s2(T value) {
        if (s1_top + 1 == s2_top)
            double_capacity();
        data[--s2_top] = value;
        Size++;
    }

    void pop_s1() {
        if (s1_top == -1) {
            cout << "Stack 1 is empty" << endl;
            return;
        }
        s1_top--;
        Size--;
    }

    void pop_s2() {
        if (s2_top == capacity) {
            cout << "Stack 2 is empty" << endl;
            return;
        }
        s2_top++;
        Size--;
    }
};