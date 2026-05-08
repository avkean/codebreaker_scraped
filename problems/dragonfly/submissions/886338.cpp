#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace __gnu_pbds;
using namespace std;

#pragma GCC optimize("Ofast")
#pragma GCC optimize ("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")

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
// const ll mod = 998244353;

const ll inf = 1e9;
const ll biginf = 1e18;
const int maxN = 2 * 1e5 + 15;
const int maxD = 2 * 1e6 + 15;

set<int> st[maxN];
vector<int> g[maxN];
int n, d, b[maxN], s[maxN], h[maxD], fnw[maxN], in[maxN], out[maxN], rev[maxN], tim;
void init(int v, int p) {
    in[v] = ++tim; rev[tim] = v;
    for (int u : g[v]) {
        if (u == p) continue;
        init(u, v);
    }

    out[v] = tim;
}

void add(int x, int d) {
    for ( ; x <= n; x += x & -x) fnw[x] += d;
}
int get(int x) {
    int ans = 0;
    for ( ; x; x -= x & -x) ans += fnw[x];
    return ans;
}
void solve() {
    cin >> n >> d;
    for (int i = 1; i <= n; i++) cin >> b[i];
    for (int i = 1; i <= n; i++) cin >> s[i];
    for (int i = 1; i <= d; i++) cin >> h[i];

    for (int i = 1; i < n; i++) {
        int x, y; cin >> x >> y;
        g[x].pb(y); g[y].pb(x);
    }

    init(1, 1);

    int l[n + 1], r[n + 1], m[n + 1], ans[n + 1];
    for (int i = 1; i <= n; i++)
        l[i] = 0, r[i] = d + 1, ans[i] = d + 1;

    vector<int> q[d + 5];
    while (1) {
        bool f = 0;
        for (int i = 1; i <= n; i++) {
            if (l[i] > r[i]) continue; f = 1;
            m[i] = (l[i] + r[i]) / 2; q[m[i]].pb(i);
        }

        if (!f) break;

        for (int i = 0; i <= d + 1; i++) {
            if (i && i <= d) add(in[h[i]], 1);
            for (int j : q[i]) {
                if (get(out[j]) - get(in[j] - 1) >= b[j]) {
                    ans[j] = i; r[j] = i - 1;
                } else l[j] = i + 1;
            }
        }

        for (int i = 1; i <= n; i++) q[m[i]].clear();
        for (int i = 1; i <= d; i++) add(in[h[i]], -1);
    }

    
    vector<int> vec;
    for (int i = 1; i <= n; i++) q[ans[i]].pb(i);
    for (int i = d + 1; i >= 1; i--) {
        for (int j : q[i]) {
            bool f = 1;
            auto it = st[s[j]].upper_bound(in[j]);
            if (it != st[s[j]].begin()) {
                --it; if (*it <= in[j] && out[j] <= out[rev[*it]]) f = 0;
            }

            if (f) {
                it = st[s[j]].lower_bound(in[j]);
                while (it != st[s[j]].end() && *it <= out[j]) {
                    add(*it, -1); add(out[rev[*it]] + 1, 1); it = st[s[j]].erase(it);
                }

                st[s[j]].insert(in[j]);
                add(in[j], 1); add(out[j] + 1, -1);
            }
        }

        if (i <= d) vec.pb(get(in[h[i]]));
    }

    reverse(all(vec));
    for (int i : vec) cout << i << ' ';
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