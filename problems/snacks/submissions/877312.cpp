#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace __gnu_pbds;
using namespace std;

// #pragma GCC optimize("Ofast")
// #pragma GCC optimize ("unroll-loops")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")

#define ff first
#define sc second
#define pb push_back
#define ll long long
#define pll pair<ll, ll>
#define pii pair<int, int>
#define ull unsigned long long
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
mt19937_64 rngl(chrono::steady_clock::now().time_since_epoch().count());

// #define int long long
// #define int unsigned long long

#define ordered_set(T) tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>
// #define ordered_multiset(T) tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>

const ll mod = 1e9 + 7;
// const ll mod = 998244353;

const ll inf = 1e9;
const ll biginf = 1e18;
const int maxN = 2 * 1e5 + 15;

void solve() {
    int n, q;
    cin >> n >> q;
    int arr[n + 1]; map<int, int> cnt; ll sum = 0;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i]; cnt[arr[i]]++; sum += arr[i];
    }

    cout << sum << '\n';
    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;

        vector<int> ers; int cur = 0;
        auto it = cnt.lower_bound(l);
        for ( ; it != cnt.end(); ++it) {
            if ((*it).ff > r) break;
            cur += (*it).sc; sum -= 1LL * (*it).ff * (*it).sc; ers.pb((*it).ff);
        }

        for (int i : ers) cnt.erase(i);
        cnt[x] += cur; sum += 1LL * x * cur; cout << sum << '\n';
    }
}
int32_t main() { 
// #ifndef ONLINE_JUDGE
//     freopen("input.txt", "r", stdin);
//     freopen("output.txt", "w", stdout);
// #endif
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
        // cout << '\n';
    }
    return 0;
}