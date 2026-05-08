#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    vector<vector<int>> pos(26);
    int n = s.size();
    for (int i = 0; i < n; ++i)
        pos[s[i] - 'a'].push_back(i);

    long long ans = 0;
    int idx = -1;

    for (char c : t) {
        int ch = c - 'a';
        if (pos[ch].empty()) {
            cout << -1 << "\n";
            return 0;
        }
        auto it = upper_bound(pos[ch].begin(), pos[ch].end(), idx);
        if (it == pos[ch].end()) {
            ans += n - idx - 1;
            idx = pos[ch][0];
            ans += idx + 1;
        } else {
            ans += *it - idx;
            idx = *it;
        }
    }

    cout << ans << "\n";
    return 0;
}
