#include <iostream>
#include <vector>
using namespace std;

struct sequential {
    int Size;
    int capacity;
    int* data;

    sequential(int size) : Size(0), capacity(size * 2), data(new int[size * 2]) {}                            // 初始化构造顺序表
    sequential(vector<int> vec) : Size(vec.size()), capacity(vec.size() * 2), data(new int[vec.size() * 2]) { // 利用数组构造顺序表
        for (int i = 0; i < Size; ++i) {
            data[i] = vec[i];
        }
    }
};

bool erase(sequential& seq, int val) {
    int k = 0;
    for (int i = 0; i < seq.Size; ++i)
        if (seq.data[i] != val)
            seq.data[k++] = seq.data[i]; // 如果不是要删除的元素，就把它放到前面

    seq.Size = k; // 更新顺序表的大小 
    return true;
}

int main() {
    vector<int> vec = {1, 2, 3, 4, 5, 6, 5, 7, 8, 9};
    sequential seq(vec);

    for (int i = 0; i < seq.Size; ++i) {
        cout << seq.data[i] << " ";
    }
    cout << endl;

    int test = 5;
    erase(seq, test);

    for (int i = 0; i < seq.Size; ++i) {
        cout << seq.data[i] << " ";
    }
    cout << endl;

    delete[] seq.data;
    return 0;
}
