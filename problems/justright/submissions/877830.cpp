// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 200007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int n, k;
int a[maxn];
int psum[maxn];

bool check(int mid) {
    int lbound = 0;
    for (int i = 0; i <= n; i++) {
        int targ = mid + psum[i];
        lbound += n + 1 - (lower_bound(psum, psum + (n + 1), targ) - psum);
    }
    return lbound >= k;
}

void solve() {
    cin >> n >> k;
    int r = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        r += a[i];
    }
    psum[0] = 0;
    for (int i = 1; i <= n; i++) {
        psum[i] = a[i - 1] + psum[i - 1];
    }
    int l = 0;
    int ans = 0;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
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