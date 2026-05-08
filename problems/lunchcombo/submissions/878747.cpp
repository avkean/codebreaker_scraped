// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 300007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

//instead of trying to minimize the sum, we minimize the largest element
//then to find the sum, find the sum of all smaller combos first, then add the remainder * (minimum maximum combo) 

int m, s, k;
int a[maxn], b[maxn];

int smaller(int arr[], int sz, int target) {
    int l = 0, r = sz - 1;
    int ans = -1;
    while(l <= r) {
        int mid = (l + r) / 2;
        if (arr[mid] <= target) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return ans;
}

bool check(int mid) {
    int buy = 0;
    for (int i = 0; i < m; i++) {
        int left = mid - a[i];
        buy += smaller(b, s, left) + 1;
    }
    return buy >= k;
}

void solve() {
    cin >> m >> s >> k;
    for (int i = 0; i < m; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < s; i++) {
        cin >> b[i];
    }
    sort(a, a + m);
    sort(b, b + s);
    int l = 0, r = inf;
    int minmax = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            minmax = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    int psum[s + 1];
    psum[0] = 0;
    for (int i = 1; i <= s; i++) {
        psum[i] = psum[i - 1] + b[i - 1];
    }
    int added = 0;
    int track = 0;
    for (int i = 0; i < m; i++) {
        if (a[i] >= minmax) continue;
        int left = max(0ll, minmax - a[i]);
        // cerr << left << '\n';
        int canbuy = smaller(b, s, left - 1) + 1;
        added += canbuy;
        // cerr << smaller(b, s, left - 1) + 1 << ' ' << psum[smaller(b, s, left - 1) + 1] << '\n';
        track += psum[smaller(b, s, left - 1) + 1] + a[i] * canbuy;
    }
    // cerr << added << ' ' << track << '\n';
    if (added < k) {
        track += (k - added) * minmax;
    }
    cout << track;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}