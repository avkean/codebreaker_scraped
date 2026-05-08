
// Hallelujah, praise the one who set me free
// Hallelujah, death has lost its grip on me
// You have broken every chain, There's salvation in your name
// Jesus Christ, my living hope
#include <bits/stdc++.h> 
using namespace std;

template <class T>
inline bool mnto(T& a, T b) {return a > b ? a = b, 1 : 0;}
template <class T>
inline bool mxto(T& a, T b) {return a < b ? a = b, 1: 0;}
#define REP(i, s, e) for (int i = s; i < e; i++)
#define RREP(i, s, e) for (int i = s; i >= e; i--)
typedef long long ll;
typedef long double ld;
#define MP make_pair
#define FI first
#define SE second
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
#define MT make_tuple
typedef tuple<int, int, int> iii;
#define ALL(_a) _a.begin(), _a.end()
#define pb push_back
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<ii> vii;

#ifndef DEBUG
#define cerr if (0) cerr
#endif

#define INF 1000000005
#define LINF 1000000000000000005ll
#define MOD 1000000007
#define MAXN 65

ll fpow(ll b, ll p) {
    ll res = 1;
    while (p) {
        if (p & 1) {
            res = res * b % MOD;
        }
        p >>= 1;
        b = b * b % MOD;
    }
    return res;
}

int n, m, k;
vi adj[MAXN], uadj[MAXN];
ii cd[MAXN];
bool vis[MAXN];

vii path(int u, int p, int b) {
    vii res;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (v == b) {
            res.pb(MP(min(v, u), max(v, u)));
            return res;
        }
        vii tmp = path(v, u, b);
        if (tmp.empty()) continue;
        res = tmp;
        res.pb(MP(min(v, u), max(v, u)));
        return res;
    }
    return res;
}

int main() {
#ifndef DEBUG
    ios::sync_with_stdio(0), cin.tie(0);
#endif
    cin >> n >> m >> k;
    REP (i, 1, n) {
        int a, b; cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    REP (i, 0, m) {
        cin >> cd[i].FI >> cd[i].SE;
    }
    ll ans = 0;
    vector<vii> v;
    REP (i, 0, m) {
        v.pb(path(cd[i].FI, -1, cd[i].SE));
    }
    REP (j, 0, m) {
        set<ii> tst;
        for (ii z : v[j]) {
            tst.insert(z);
        }
        REP (k, j + 1, m) {
            for (ii z : v[k]) {
                if (tst.find(z) != tst.end()) {
                    uadj[j].pb(k);
                    uadj[k].pb(j);
                }
            }
        }
    }
    REP (i, 0, 1 << m) {
        set<ii> st;
        int comp = 0;
        memset(vis, 0, sizeof vis);
        REP (j, 0, m) {
            if (i >> j & 1) {
                for (ii z : v[j]) {
                    st.insert(z);
                }
                if (!vis[j]) {
                    vis[j] = 1;
                    comp++;
                    auto dfs = [&] (auto &&self, int u) {
                        if (0) {
                            return;
                        }
                        for (int v : uadj[u]) {
                            if (vis[v]) continue;
                            if (i >> v & 1) {
                                vis[v] = 1;
                                self(self, v);
                            }
                        }
                    };
                    dfs(dfs, j);
                }
            }
        }
        // b == 0 means +
        int pop = __builtin_popcount(i);
        bool b = pop % 2;
        cerr << st.size() << ' ' << pop << '\n';
        if (!b) {
            ans += fpow(k, n - 1 - st.size() + comp);
        } else {
            ans -= fpow(k, n - 1 - st.size() + comp);
        }
        ans %= MOD;
        if (ans < 0) {
            ans += MOD;
        }
    }
    cout << ans << '\n';
    return 0;
}
