
// Hallelujah, praise the one who set me free
// Hallelujah, death has lost its grip on me
// You have broken every chain, There's salvation in your name
// Jesus Christ, my living hope
#include <bits/stdc++.h> 
using namespace std;

#define REP(i, s, e) for (int i = (s); i < (e); i++)
#define RREP(i, s, e) for (int i = (s); i >= (e); i--)
template <class T>
inline bool mnto(T& a, T b) {return a > b ? a = b, 1 : 0;}
template <class T>
inline bool mxto(T& a, T b) {return a < b ? a = b, 1: 0;}
typedef long long ll;
typedef long double ld;
#define FI first
#define SE second
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
typedef tuple<int, int, int> iii;
#define ALL(_a) _a.begin(), _a.end()
#define SZ(_a) (int) _a.size()
#define pb push_back
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<ii> vii;
typedef vector<iii> viii;

#ifndef DEBUG
#define cerr if (0) cerr
#endif

const int INF = 1000000005;
const ll LINF = 1000000000000000005ll;
const int MAXN = 5005;

int n;
int w[MAXN], p[MAXN];
vi adj[MAXN];
ll ans;
ll memo[MAXN][MAXN];

int dep[MAXN], pre[MAXN], pst[MAXN], ptr;
int lca[MAXN][MAXN];
vi ol[MAXN][MAXN];
vi sub[MAXN];
void root(int u) {
    pre[u] = ptr++;
    sub[u].pb(u);
    for (int v : adj[u]) {
        dep[v] = dep[u] + 1;
        root(v);
        for (int w : sub[v]) {
            sub[u].pb(w);
        }
    }
    pst[u] = ptr;
    for (int v : sub[u]) {
        lca[v][u] = lca[u][v] = u;
        ol[u][u].pb(v);
        if (u != v) {
            ol[u][v].pb(u);
        }
    }
    if (SZ(adj[u]) == 2) {
        for (int x : sub[adj[u][0]]) {
            for (int y : sub[adj[u][1]]) {
                lca[x][y] = lca[y][x] = u;
                ol[u][x].pb(y); ol[u][y].pb(x);
            }
        }
    }
}

ll dp(int u, int v);

inline int getch(int x, int v) {
    int c = adj[x][0];
    if (!(pre[c] <= pre[v] && pre[v] < pst[c])) {
        c = adj[x][1];
    }
    return c;
}
ll mn1[MAXN][MAXN];
ll getmn1(int x, int a) {
    if (mn1[x][a] != -1) {
        return mn1[x][a];
    }
    int c = getch(x, a);
    ll res = LINF;
    for (int z : ol[c][a]) {
        mnto(res, dp(a, z) + (ll) w[x] * (dep[z] - dep[x]));
    }
    return mn1[x][a] = res;
}
ll mn2[MAXN][MAXN];
ll getmn2(int x, int z) {
    if (mn2[x][z] != -1) {
        return mn2[x][z];
    }
    int c = getch(x, z);
    ll res = LINF;
    for (int a : ol[c][z]) {
        mnto(res, dp(a, z));
    }
    return mn2[x][z] = res;
}
ll mn3[MAXN][MAXN];
ll getmn3(int x, int y) {
    if (mn3[x][y] != -1) {
        return mn3[x][y];
    }
    ll res = LINF;
    int c = getch(x, y);
    int c2 = adj[x][0] == c ? adj[x][1] : adj[x][0];
    for (int a : sub[c2]) {
        mnto(res, getmn1(x, a) + (ll) w[a] * (dep[y] - dep[x]));
    }
    return mn3[x][y] = res;
}
ll mn4[MAXN][MAXN];
ll getmn4(int x, int y) {
    if (mn4[x][y] != -1) {
        return mn4[x][y];
    }
    ll res = LINF;
    int c = getch(x, y);
    int c2 = adj[x][0] == c ? adj[x][1] : adj[x][0];
    for (int z : sub[c2]) {
        mnto(res, getmn2(x, z) + (ll) w[y] * (dep[z] - dep[x]) + w[x]);
    }
    return mn4[x][y] = res;
}

ll dp(int u, int v) {
    if (memo[u][v] != -1) {
        return memo[u][v];
    }
    int x = lca[u][v];
    if (adj[x].empty()) {
        assert(u == x && v == x);
        return w[x];
    }
    ll res = LINF;
    if (SZ(adj[x]) == 1) {
        int c = adj[x][0];
        if (u == x) {
            for (int y : ol[c][v]) {
                assert(lca[y][v] == c);
                mnto(res, dp(y, v) + w[x]);
            }
        } else {
            assert(v == x);
            for (int y : ol[c][u]) {
                assert(lca[y][u] == c);
                mnto(res, dp(u, y) + (ll) w[x] * (dep[y] - dep[x]) + w[u]);
            }
        }
    } else if (v == x) {
        int c = getch(x, u);
        int c2 = adj[x][0] == c ? adj[x][1] : adj[x][0];
        for (int y : ol[c][u]) {
            // getmn3(x, y) = getmn1(x, a) + (ll) w[a] * (dep[y] - dep[x])
            mnto(res, getmn3(x, y) + dp(u, y) + w[u]);
        }
    } else if (u == x) {
        int c = getch(x, v);
        int c2 = adj[x][0] == c ? adj[x][1] : adj[x][0];
        for (int y : ol[c][v]) {
            // getmn4(x, y) = getmn2(x, z) + (ll) w[y] * (dep[z] - dep[x]) + w[x]
            mnto(res, getmn4(x, y) + dp(y, v));
        }
    } else {
        int c = getch(x, u);
        int c2 = adj[x][0] == c ? adj[x][1] : adj[x][0];
        mnto(res, getmn1(x, u) + w[u] + getmn2(x, v));
    }
    return memo[u][v] = res;
}

int main() {
    #ifndef DEBUG
    ios::sync_with_stdio(0), cin.tie(0);
    #endif
    cin >> n;
	assert(n < MAXN);
    REP (i, 1, n + 1) {
        cin >> w[i];
    }
    REP (i, 2, n + 1) {
        cin >> p[i];
        adj[p[i]].pb(i);
    }
    root(1);
    ans = LINF;
    if (n == 1) {
        ans = 0;
    }
    memset(memo, -1, sizeof memo);
    memset(mn1, -1, sizeof mn1);
    memset(mn2, -1, sizeof mn2);
    memset(mn3, -1, sizeof mn3);
    memset(mn4, -1, sizeof mn4);
    REP (i, 2, n + 1) {
        mnto(ans, dp(i, 1) - w[i]);
    }
    cout << ans << '\n';
    return 0;
}
