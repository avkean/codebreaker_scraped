#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    int n, m, k; cin >> n >> m >> k;

    vector<int> d(m);
    for (int i = 0; i < m; i++) cin >> d[i];

    vector<int> mos(k);
    for (int i = 0; i < k; i++) cin >> mos[i];

    vector<int> cnt(m, 0);

    for (int i = 0; i < m; i++) {
        int step = d[i];
        for (int j = 0; j < k; j++) {
            if (mos[j] <= n && mos[j] % step == 0) {
                cnt[i]++;
            }
        }
    }

    int best = *min_element(cnt.begin(), cnt.end());

    vector<int> ans;
    for (int i = 0; i < m; i++) {
        if (cnt[i] == best) {
            ans.push_back(i + 1);
        }
    }

    cout << ans.size() << "\n";
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << ans[i] << (i + 1 == (int)ans.size() ? '\n' : ' ');
    }

    return 0;
}