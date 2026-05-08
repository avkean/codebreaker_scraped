// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 500007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int n, l, h;
long double c[maxn], w[maxn];

/*
essentially we can do binary search for this problem
in the check function, we have to check if mid is the answer
hence we find if there is any range that has the cost per gram >= mid
hence we have to verify if:
sum(c) / sum(w) >= mid
sum(c) >= sum(w * mid)
sum(c - w * mid) >= 0
we can verify this using some prefix sum
*/

bool check(long double mid) {
    long double psum[n + 1];
    psum[0] = 0;
    for (int i = 1; i <= n; i++) {
        psum[i] = psum[i - 1] + (c[i - 1] - mid * w[i - 1]);
    }
    deque<int> dq;
    for (int r = l; r <= n; r++) {
        int idx = r - l;
        while (!dq.empty() && psum[dq.back()] >= psum[idx]) { //we only keep the minimum indices
            dq.pop_back();
        }
        dq.push_back(idx); //add new candidates
        while (!dq.empty() && dq.front() < r - h) { // remove out of range elements
            dq.pop_front();
        }
        if (!dq.empty()) {
            if (psum[r] - psum[dq.front()] >= 0) { // see if sum(c - w * mid) >= 0 with the minimum psum[l]
                return true;
            }
        }
    }
    return false;
}

void solve() {
    cin >> n >> l >> h;
    for (int i = 0; i < n; i++) {
        cin >> c[i] >> w[i];
    }
    long double left = 0, right = 1e9;
    long double ans = -1;
    for (int i = 0; i < 100; i++) {
        long double mid = (left + right) / 2;
        if (check(mid)) {
            ans = mid;
            left = mid;
        } else {
            right = mid;
        }
    }
    cout << fixed << setprecision(9) << ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}