#include <iostream>
#include <vector>
using namespace std;

int solution(vector<int> vec) {
    int r = vec.size();
    int l = 0;
    int mid = l + (r - l) / 2;

    while (l < r) {
        if (mid < vec[mid])
            r = mid;
        else if (mid >= vec[mid])
            l = mid + 1;
        mid = l + (r - l) / 2;
    }

    return l;
}