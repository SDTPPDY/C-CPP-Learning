#include <iostream>
#include <string>
#include <vector>
using namespace std;

int get_longest_string(string str) {
    vector<int> tag(26, 0);
    int l = 0;
    int ans = 0;

    for (int r = 0; r < str.length(); ++r) {
        tag[str[r] - 'a']++;

        while (tag[str[r] - 'a'] > 1) {
            tag[str[l] - 'a']--;
            l++;
        }

        ans = max(ans, r - l + 1);
    }

    return ans;
}

int main() {
    string str;
    cin >> str;
    cout << get_longest_string(str) << endl;
}