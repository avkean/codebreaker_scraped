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

/*
basically the idea is, we loop through every range for a column (start and end of a column)
then we use sliding window to see which two columns can create the largest rectangle
quite fun qn, nice tech
*/

int n, m;
int psum[207][207];
char graph[207][207];

int find_psum(int r1, int c1, int r2, int c2) {
    return psum[r2 + 1][c2 + 1] - psum[r1][c2 + 1] - psum[r2 + 1][c1] + psum[r1][c1];
}

bool check(int s, int e, int l, int r) {
    if (find_psum(s, l, s, r) > 0) return false;
    if (find_psum(e, l, e, r) > 0) return false;
    if (find_psum(s, l, e, l) > 0) return false;
    if (find_psum(s, r, e, r) > 0) return false;
    return true;
}

void solve() {
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> graph[i][j];
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            psum[i][j] = (graph[i - 1][j - 1] == 'X');
            psum[i][j] += psum[i - 1][j] + psum[i][j - 1] - psum[i - 1][j - 1];
        }
    }
    int ans = 0;
    for (int s = 0; s < n; s++) {
        for (int e = s; e < n; e++) {
            int l = 0;
            for (int r = 0; r < m; r++) {
                if (graph[s][r] == 'X' || graph[e][r] == 'X') {
                    l = r + 1;
                    continue;
                }
                if (check(s, e, r, r)) {
                    while (l < r && !check(s, e, l, l)) {
                        l++;
                    }
                    ans = max(ans, (e - s + 1) * (r - l + 1));
                }
            }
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