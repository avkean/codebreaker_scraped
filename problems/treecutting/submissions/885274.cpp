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

// #define ordered_set(T) tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>
// #define ordered_multiset(T) tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>

// const ll mod = 1e9 + 7;
const ll mod = 998244353;

const ll inf = 1e9;
const ll biginf = 1e18;
const int maxN = 3 * 1e5 + 15;

vector<int> g[maxN];
int n, dep[maxN], ans;
void init(int v, int p) {
    for (int u : g[v]) {
        if (u == p) continue;
        init(u, v); dep[v] = max(dep[v], dep[u] + 1);
    }
}

void dfs(int v, int p, int up, int mx) {
    vector<pii> vec;
    for (int u : g[v]) {
        if (u == p) continue;
        vec.pb({dep[u], u});
    }

    sort(rall(vec));

    if (vec.size() >= 1) ans = max(ans, vec[0].ff + 1 + max(mx + 1, 0));
    if (vec.size() >= 2) ans = max(ans, vec[0].ff + vec[1].ff + 2 + max(mx + 1, 0));
    if (vec.size() >= 3) ans = max(ans, vec[0].ff + vec[1].ff + vec[2].ff + 3);

    vector<pii> best;
    best.pb({up, -1}); best.pb({-1, -1}); best.pb({-1, -1});
    for (auto i : vec) best.pb(i);

    sort(rall(best));

    for (int u : g[v]) {
        if (u == p) continue;
        if (u == best[0].sc) dfs(u, v, best[1].ff + 1, max(mx, best[1].ff + best[2].ff + 2));
        else if (u == best[1].sc) dfs(u, v, best[0].ff + 1, max(mx, best[0].ff + best[2].ff + 2));
        else dfs(u, v, best[0].ff + 1, max(mx, best[0].ff + best[1].ff + 2));
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y; cin >> x >> y;
        g[x].pb(y); g[y].pb(x);
    }

    init(1, 1); dfs(1, 1, -1, -inf);

    cout << ans;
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
        cout << '\n';
    }
    return 0;
}