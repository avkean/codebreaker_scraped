#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define fori(n) for(int i=0;i<n;i++)
#define forj(n) for(int j=0;j<n;j++)
#define fi first
#define se second
#define str string
#ifdef _WIN32
    #define getchar_unlocked _getchar_nolock
#endif
using namespace std;
inline void read(int& x) {
    x = 0;
    char ch;
    do { ch = getchar_unlocked(); } while (ch < '0' || ch > '9');
    while (ch >= '0' && ch <= '9') {
        x = (x << 3) + (x << 1) + ch - '0';
        ch = getchar_unlocked();
    }
}
bool check(int f, int n, const vector<int>& v, const vector<pair<int, int>>& p) {
    vector<int> req(n);
    fori(n) {
        if (f <= p[i].fi) req[i] = 0;
        else req[i] = (f - p[i].fi + p[i].se - 1) / p[i].se;
    }
    sort(req.begin(), req.end());
    fori(n) if (v[i] < req[i]) return false;
    return true;
}
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    read(n); read(m);
    vector<int> v(n);
    fori(n) read(v[i]);
    sort(v.begin(), v.end());
    vector<int> x(n), t(n);
    fori(n) read(x[i]);
    fori(n) read(t[i]);
    vector<pair<int, int>> p(n);
    fori(n) p[i] = {x[i], m - t[i]};
    int low = 0, high = 2e18, ans = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (check(mid, n, v, p)) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    cout << ans << endl;
}