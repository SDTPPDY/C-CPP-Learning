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

bool kmp(string s, string p) {
    int m = s.length(), n = p.length();
    vector<int> nxt = getNext(p);
    int i = 0, j = 0;
    while (i < m && j < n) {
        if (j == -1 || s[i] == p[j])
            i++, j++;
        else
            j = nxt[j];
    }

    return j == n ? 1 : 0;
}

bool fun(string s, string p) {
    int n = p.length();
    if (n > s.length())
        return 0;
    for (int i = 0; i < n; ++i) {
        string other = p.substr(i) + p.substr(0, i);
        if (kmp(s, other))
            return 1;
    }
    return 0;
}

int main() {
    int m;
    cin >> m;
    while (m--) {
        string s, p;
        cin >> p >> s;
        cout << (fun(s, p) ? "YES" : "NO") << endl;
    }
}