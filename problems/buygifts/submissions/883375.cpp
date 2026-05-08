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
essentially the crucial observation for this problem is just that it's bsearch
and when we check we have to check two things:
- if all friends can be accomodated.
- if there is one shop that has more than one valid gift so that we can buy from that shop instead of the other shop to reduce the number of shops to m - 1
*/

int n, m;
vector<vector<int>> p;

bool check(int mid) {
    int bruh[m];
    memset(bruh, 0, sizeof(bruh));
    bool sus = 0;
    for (int i = 0; i < n; i++) {
        int can = 0;
        for (int j = 0; j < m; j++) {
            if (p[i][j] >= mid) {
                bruh[j]++;
                can++;
            }
        }
        sus |= (can > 1);
    }
    for (int i = 0; i < m; i++) {
        if (bruh[i] == 0) return false;
    }
    return sus;
}

void solve() {
    cin >> n >> m;
    p.assign(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> p[i][j];
        }
    }
    int happiness = inf;
    for (int j = 0; j < m; j++) {
        int happiest = 0;
        for (int i = 0; i < n; i++) {
            happiest = max(happiest, p[i][j]);
        }
        happiness = min(happiness, happiest);
    }
    if (n < m) {
        cout << happiness;
        return;
    }
    int l = 0, r = 1e9;
    int ans = -1;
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