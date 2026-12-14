#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> buildNext(const string& p) {
    int len = p.size();
    vector<int> next(len, 0);
    int j = 0;
    int k = -1;
    while (j < len - 1) {
        if (k == -1 || p[j] == p[k]) {
            ++j;
            ++k;
            next[j] = k;
        } else {
            k = next[k];
        }
    }
    return next;
}

int KMP(const string& s, const string& p) {
    vector<int> next = buildNext(p);
    int i = 0, j = 0;
    while (i < s.size() && j < p.size()) {
        if (j == -1 || s[i] == p[j]) {
            ++i;
            ++j;
        } else {
            j = next[j];
        }
    }
    
    return j == p.size() ? i - j : -1;
}