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
think which mole ends up after deletion
observation is, if a[i - 1] <= x <= a[i], then x will be the (x - i)th number since all numbers before it are deleted
we need to subtract a[i] by i because in every round when we try to insert, we need to add it to a[i] - 1th position, not a[i]th pos
we have to simulate the process backwards
we have variables
inc means how much each round can push mole 1 forward by
rounds means how many rounds we can jump forward before reaching the next a[i]
formula (a[inc] - ans + inc - 1) / inc is ceiling division: “how many increments of size inc are needed to catch up to a[inc].”
we run the loop until we've process all
*/

void solve() {
    int n, k;
    cin >> n >> k;
    int a[n + 1];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        a[i] -= i;
    }
    if (a[0] != 1) {
        cout << 1;
        return;
    }
    a[n] = 2e9;
    int ans = 1;
    int inc = 1;
    while (inc < n) {
        int rounds = (a[inc] - ans + inc - 1) / inc;
        if (rounds >= k) {
            ans += k * inc;
            k = 0;
            break;
        }
        ans += rounds * inc;
        k -= rounds;
        while (a[inc] <= ans) inc++;
    }
    ans += k * n;
    cout << ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}