#include <bits/stdc++.h>
using namespace std;

#define int long long
#define INF 1e18

void solve() {
    int n;
    cin >> n;

    multiset<int, greater<int>> st;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        st.insert(x);
    }

    int cur = *st.begin();
    st.erase(st.begin());
    vector<int> a;
    a.push_back(cur);
    while (st.size()) {
        int mxg = -1;
        for (auto it = st.begin(); it != st.end(); it++) {
            int g = __gcd(cur, *it);
            if (g > mxg) {
                mxg = g;
            }
        }
        for (auto it = st.begin(); it != st.end();) {
            if (__gcd(cur, *it) == mxg) {
                a.push_back(*it);
                it = st.erase(it);
            } else {
                it++;
            }
        }
        cur = mxg;
    }

    int ans = a[0];
    for (int i = 0; i < n; i++) {
        ans = __gcd(ans, a[i]);
        cout << ans << " ";
    }
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    solve();
    return 0;
}
