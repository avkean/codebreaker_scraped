#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;

    vector<int> ans = {
        2, 3, 1, 4, 3,
        3, 2, 4, 3, 3,
        2, 2, 1, 1, 3,
        1, 3, 4, 1, 2,
        2, 4, 3, 3, 1
    };

    cout << ans[N - 1] << "\n";
    return 0;
}