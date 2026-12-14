#include <iostream>
#include <vector>
using namespace std;

vector<int> getNext(string p) {
    int len = p.length();
    vector<int> nxt(len, -1);
    int k = -1, j = 0;
    while (j < len - 1) {
        if (k == -1 || p[j] == p[k]) {
            k++, j++;
            nxt[j] = k;
        }
        else
            k = nxt[k];
    }

    return nxt;
}

int kmp(string s, string p) {
    int m = s.length(), n = p.length();
    vector<int> nxt = getNext(p);
    int i = 0, j = 0;
    int tag = 0;
    while (i < m) {
        if (j == -1 || s[i] == p[j])
            i++, j++;
        else
            j = nxt[j];

        if (j == n)
            tag++, j = 0;
    }

    return tag;
}

int main() {
    string s, p;
    cin >> s >> p;
    while (s != "#") {
        int count = kmp(s, p);
        cout << count << endl;
        cin >> s >> p;
    }
}