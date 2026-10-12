#include <iostream>
#include <vector>
using namespace std;

vector<int> min_triple_distance(const vector<int>& s1,
                                const vector<int>& s2,
                                const vector<int>& s3) {
    int best = INT_MAX;
    vector<int> result{0, 0, 0, best};
    int i = 0, j = 0, k = 0;

    while (i < s1.size() && j < s2.size() && k < s3.size()) {
        int a = s1[i], b = s2[j], c = s3[k];
        int max = std::max({a, b, c});
        int min = std::min({a, b, c});
        int temp = max - min;

        if (temp < best) {
            best = temp;
            result = {a, b, c, best};
        }

        if (min == a)
            i++;
        else if (min == b)
            j++;
        else
            k++;
    }
    return result;
}

int main() {
    vector<int> s1 = {-1, 0, 9};
    vector<int> s2 = {-25, -10, 10, 11};
    vector<int> s3 = {2, 9, 17, 30, 41};

    vector<int> result = min_triple_distance(s1, s2, s3);
    for (int i = 0; i < 3; ++i) {
        cout << result[i] << " ";
    }

    cout << endl;
    cout << 2 * result[3] << endl;
    cout << endl;

    return 0;
}