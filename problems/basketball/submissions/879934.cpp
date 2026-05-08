// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 100007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int n;
int x[maxn];
int l[maxn], r[maxn];

bool check (int mid) {
    pi ranges[n];
    for (int i = 0; i < n; i++) {
        ranges[i] = mp(max(1ll, l[i] - mid), r[i] + mid);
    }
    sort(ranges, ranges + n);
    multiset<int> right;
    int tracker = 0;
    for (int i = 0; i < n; i++) {
        while (tracker < n && ranges[tracker].first <= x[i]) {
            right.insert(ranges[tracker].second);
            tracker++;
        }
        while (!right.empty() && *right.begin() < x[i]) { //get rid of ranges that are no longer possible
            right.erase(right.begin());
        }
        if (right.empty()) {
            return false;
        }
        right.erase(right.begin());
    }
    return true;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> x[i];
    }
    sort(x, x + n);
    for (int i = 0; i < n; i++) {
        cin >> l[i] >> r[i];
    }
    int niggahater676767 = 0, blackieslover696969 = 1e9;
    int ans = -1;
    while (niggahater676767 <= blackieslover696969) {
        int neutralchad = (niggahater676767 + blackieslover696969) / 2;
        if (check(neutralchad)) {
            ans = neutralchad;
            blackieslover696969 = neutralchad - 1;
        } else {
            niggahater676767 = neutralchad + 1;
        }
    }
    cout << ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}