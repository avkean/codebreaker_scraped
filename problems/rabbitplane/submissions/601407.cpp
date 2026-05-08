#include <bits/stdc++.h>

using namespace std;

#define int long long
#define INF 1e15

void solve() {
    int n, d;
    cin >> n >> d;

    vector<int> s(n);
    for (int i = 0; i < n; i++) {
        cin >> s[i];
    }

    auto check = [&](int k) {
        int l = 0, r = n - 1;
        while (l <= r) {
            int first_door = (l + r) / 2;

            bool can = true;
            for (int i = 0; i < first_door; i++)
                if (s[i] * (first_door - i) > k)
                    can = false;
            if (!can) {
                r = first_door - 1;
                continue;
            }

            set<int> doors;
            doors.insert(first_door);

            for (int i = first_door + 1; i < n; i++) {
                // find closest door
                if (doors.size() == 1) {
                    if (s[i] * abs(*doors.begin() - i) <= k) continue;
                } else {
                    auto it1 = doors.lower_bound(i);
                    if (it1 == doors.begin() && s[i] * abs(*it1 - i) <= k) continue;
                    auto it2 = prev(it1);
                    if (it1 != doors.end() && s[i] * abs(*it1 - i) <= k) continue;
                    if (it1 != doors.begin() && s[i] * abs(*it2 - i) <= k) continue;
                }

                // place next door
                int new_door = min(i + k / s[i], n - 1);
                for (int j = i; j < new_door; j++) {
                    while (new_door > j && s[j] * (new_door - j) > k) {
                        new_door--;
                    }
                }
                doors.insert(new_door);
                i = new_door;
            }

            if ((int) doors.size() <= d) return true;
            l = first_door + 1;
        }
        return false;
    };

    int ans = INF, l = 1, r = INF;
    while (l <= r) {
        int m = (l + r) / 2;
        if (check(m)) {
            ans = min(ans, m);
            r = m - 1;
        } else {
            l = m + 1;
        }
    }
    cout << ans;
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}
