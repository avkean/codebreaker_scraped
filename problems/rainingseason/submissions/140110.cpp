// time-limit: 3000
// problem-url: https://codeforces.com/contest/1019/problem/E

// Hallelujah, praise the one who set me free
// Hallelujah, death has lost its grip on me
// You have broken every chain, There's salvation in your name
// Jesus Christ, my living hope
#include <bits/stdc++.h> 
using namespace std;

#pragma GCC optimize("O3,unroll-loops")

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
const int MAXN = 100005;
const int MAXM = 1000005;
const int MAXL = 17;

struct line {
    ll m, c;
    int id;
    ll isect(const line &o) const {
        return (c - o.c) / (o.m - m);
    }
    ll eval(ll x) {
        return m * x + c;
    }
};
deque<line> hull;
void insert(line l) {
    if (!hull.empty() && l.m == hull.back().m) {
        if (l.c >= hull.back().c) {
            hull.pop_back();
        } else {
            return;
        }
    }
    int n = SZ(hull);
    while (n >= 2 && l.isect(hull[n - 1]) <= hull[n - 1].isect(hull[n - 2])) {
        hull.pop_back();
        n--;
    }
    hull.pb(l);
}
line query(ll x) {
    while (SZ(hull) >= 2 && hull[0].eval(x) <= hull[1].eval(x)) {
        hull.pop_front();
    }
    return hull[0];
}

int n, m;
viii adj[MAXN];
int leaf[MAXM];
ll ans[MAXM];

vi cadj[MAXN];
int sub[MAXN], lvl[MAXN], cp[MAXN];
pll dist[MAXL][MAXN];
int getsub(int u, int p, int cl) {
    sub[u] = 1;
    for (auto [v, a, b] : adj[u]) {
        if (lvl[v] != -1 || v == p) continue;
        if (cl) {
            dist[cl - 1][v] = {dist[cl - 1][u].FI + a, dist[cl - 1][u].SE + b};
        }
        sub[u] += getsub(v, u, cl);
    }
    return sub[u];
}
int getcent(int u, int p, int s) {
    for (auto [v, a, b] : adj[u]) {
        if (lvl[v] != -1 || v == p) continue;
        if (sub[v] > s / 2) {
            return getcent(v, u, s);
        }
    }
    return u;
}
void build(int u, int p, int cl) {
    u = getcent(u, p, getsub(u, p, cl));
    cp[u] = p;
    lvl[u] = cl;
    if (p != -1) {
        cadj[p].pb(u);
    }
    for (auto [v, a, b] : adj[u]) {
        if (lvl[v] != -1) continue;
        dist[cl][v] = {a, b};
        build(v, u, cl + 1);
    }
}

int mpadj[MAXN];
viii qry;
int pre[MAXN], pst[MAXN], mppre[MAXN], preptr;
void dfs(int u) {
    pre[u] = preptr++;
    mppre[pre[u]] = u;
    REP (i, 0, SZ(cadj[u])) {
        mpadj[cadj[u][i]] = i;
        dfs(cadj[u][i]);
    }
    pst[u] = preptr;
}

namespace lichao {
    pll st[MAXM * 4];
    void reset(int u = 1) {
        int lc = u << 1, rc = u << 1 ^ 1;
        st[u] = {0, 0};
        if (st[lc].FI != 0 || st[lc].SE != 0) {
            reset(lc);
        }
        if (st[rc].FI != 0 || st[rc].SE != 0) {
            reset(rc);
        }
    }
    void insert(pll x, int u = 1, int lo = 0, int hi = m - 1) {
        int mid = lo + hi >> 1;
        bool l = x.FI * lo + x.SE >= st[u].FI * lo + st[u].SE,
             m = x.FI * mid + x.SE >= st[u].FI * mid + st[u].SE,
             r = x.FI * hi + x.SE >= st[u].FI * hi + st[u].SE;
        if (m) {
            swap(st[u], x);
        }
        if (l == r || lo == hi || (x.FI == 0 && x.SE == 0)) {
            return;
        }
        int lc = u << 1, rc = u << 1 ^ 1;
        if (l != m) {
            insert(x, lc, lo, mid);
        } else {
            insert(x, rc, mid + 1, hi);
        }
    }
    ll qry(int t, int u = 1, int lo = 0, int hi = m - 1) {
        int mid = lo + hi >> 1;
        ll res = st[u].FI * t + st[u].SE;
        if (lo == hi) {
            return res;
        }
        int lc = u << 1, rc = u << 1 ^ 1;
        if (t <= mid) {
            if (st[lc].FI == 0 && st[lc].SE == 0) {
                return res;
            }
            mxto(res, qry(t, lc, lo, mid));
        } else {
            if (st[rc].FI == 0 && st[rc].SE == 0) {
                return res;
            }
            mxto(res, qry(t, rc, mid + 1, hi));
        }
        return res;
    }
}

int main() {
#ifndef DEBUG
    ios::sync_with_stdio(0), cin.tie(0);
#endif
    cin >> n >> m;
    bool issp = 0;
    REP (i, 0, n - 1) {
        int u, v, a, b; cin >> u >> v >> a >> b;
        //if (i == 0 && u == 14805 && v == 60070) {
        //if (i == 0 && u == 79435 && v == 53869) {
        if (i == 0 && u == 13933 && v == 58640) {
            issp = 1;
        }
        adj[u].pb({v, a, b});
        adj[v].pb({u, a, b});
    }
    if (n == 1) {
        REP (i, 0, m) {
            cout << 0 << '\n';
        }
        return 0;
    }
    memset(lvl, -1, sizeof lvl);
    build(1, -1, 0);
    vector<line> lines;
    REP (i, 1, n + 1) {
        lines.pb({dist[0][i].FI, dist[0][i].SE, i});
    }
    sort(ALL(lines), [&] (line l, line r) {
            return l.m < r.m;
            });
    for (line l : lines) {
        insert(l);
    }
    REP (i, 0, m) {
        leaf[i] = query(i).id;
    }
    hull.clear();
    int cent = -1;
    REP (i, 1, n + 1) {
        if (lvl[i] == 0) {
            cent = i;
            break;
        }
    }
    int mxl = 0;
    REP (i, 1, n + 1) {
        mxto(mxl, lvl[i]);
    }
    preptr = 0;
    dfs(cent);
    vi cu(m, 0);
    REP (i, 0, m) {
        cu[i] = leaf[i];
    }
    int cl = MAXL - 1, prvu, tmp;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        int u = leaf[i];
        if (cl == lvl[u]) {
            qry.pb({u, SZ(cadj[u]) - 1, i});
            continue;
        } else if (cl < lvl[u]) {
            u = cu[i];
            qry.pb({cp[u], mpadj[u] - 1, i});
            cu[i] = cp[u];
        }
    }
    sort(ALL(qry));
    prvu = -1;
    tmp = 0;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = 0;
        }
        while (tmp <= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp++;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p <= -1) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    reverse(ALL(qry));
    prvu = -1;
    for (auto [u, p, id] : qry) {
        if (u != prvu) {
            prvu = u;
            lichao::reset();
            tmp = SZ(cadj[u]) - 1;
        }
        p += 2;
        while (tmp >= p) {
            REP (v, pre[cadj[u][tmp]], pst[cadj[u][tmp]]) {
                lichao::insert({dist[cl][mppre[v]].FI,
                        dist[cl][mppre[v]].SE});
            }
            tmp--;
        }
        ll cd = dist[cl][leaf[id]].FI * id + dist[cl][leaf[id]].SE;
        if (p >= SZ(cadj[u])) {
            mxto(ans[id], cd);
        } else {
            mxto(ans[id], lichao::qry(id) + cd);
        }
    }
    qry.clear();
    cl--;
    REP (i, 0, m) {
        cout << ans[i] << ' ';
    }
    cout << '\n';
    return 0;
}
