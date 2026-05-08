// time-limit: 6000
// problem-url: https://codeforces.com/problemset/problem/1190/E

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
const int MAXN = 200005;
const ld EPS = 1e-7;

using Point = pair<ld, ld>;
using Line = tuple<Point, Point, ld>;

inline ld cross(Point a, Point b) {
    return a.FI * b.SE - a.SE * b.FI;
}

inline int orient(Point a, Point b, Point c) {
    Point ta = {b.FI - a.FI, b.SE - a.SE}, tb = {c.FI - a.FI, c.SE - a.SE};
    if (ta.FI == 0 && ta.SE == 0) {
        assert(0);
    } else {
        ld c = cross(ta, tb);
        if (c > 0) {
            return 1;
        } else if (c < 0) {
            return -1;
        } else {
            return 0;
        }
    }
}

int n, m;
Point pt[MAXN];

Line line[MAXN];
int nxt[MAXN];

vi adj[MAXN];
bool vis[MAXN];
int jump[MAXN];
vi stk;
void dfs(int u) {
    stk.pb(u);
    for (int v : adj[u]) {
        assert(!vis[v]);
        vis[v] = 1;
        if (SZ(stk) < m) {
            jump[v] = 2 * n;
        } else {
            jump[v] = stk[SZ(stk) - m];
        }
        dfs(v);
    }
    stk.pop_back();
}

bool isPos(ld r) {
    REP (i, 0, n) {
        ll d2 = (ll) pt[i].FI * pt[i].FI + (ll) pt[i].SE * pt[i].SE;
        if (d2 == r * r) {
            return isPos(r + EPS);
        }
        ld tmp = acos(r / sqrt(d2));
        ld angle = atan2(pt[i].SE, pt[i].FI) + tmp;
        ld x = r * cos(angle), y = r * sin(angle);
        line[i] = Line(pt[i], Point(x, y), (ld) atan2(y, x));
    }
    sort(line, line + n, [&] (Line a, Line b) {
            return get<2>(a) < get<2>(b);
            });
    REP (i, n, 2 * n) {
        line[i] = line[i - n];
    }
    int ptr = 0;
    REP (i, 0, n) {
        mxto(ptr, i + 1);
        while (ptr - i < n && orient(get<0>(line[i]), get<1>(line[i]),
                    get<0>(line[ptr])) <= 0) {
            ptr++;
        }
        nxt[i] = ptr;
    }
    REP (i, n, 2 * n) {
        if (nxt[i - n] < n) {
            nxt[i] = nxt[i - n] + n;
        } else {
            nxt[i] = 2 * n;
        }
    }
    REP (i, 0, 2 * n + 1) {
        adj[i].clear();
    }
    REP (i, 0, 2 * n) {
        adj[nxt[i]].pb(i);
    }
    REP (i, 0, 2 * n + 1) {
        vis[i] = 0;
    }
    RREP (i, 2 * n, 0) {
        if (vis[i]) continue;
        vis[i] = 1;
        dfs(i);
    }
    REP (i, 0, n) {
        if (jump[i] >= i + n) {
            return 1;
        }
    }
    return 0;
}

ld solve() {
    ld lo = 0, hi = 2e5, mid;
    REP (i, 0, n) {
        mnto(hi, sqrt((ll) pt[i].FI * pt[i].FI + (ll) pt[i].SE * pt[i].SE));
    }
    while (hi - lo > EPS) {
        mid = (lo + hi) / 2;
        if (isPos(mid)) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    return lo;
}

int main() {
#ifndef DEBUG
    ios::sync_with_stdio(0), cin.tie(0);
#endif
    cin >> n >> m;
    REP (i, 0, n) {
        cin >> pt[i].FI >> pt[i].SE;
    }
    REP (i, 0, n) {
        if (pt[i].FI == 0 && pt[i].SE == 0) {
            cout << 0 << '\n';
            return 0;
        }
    }
    ld ans = solve();
    REP (i, 0, n) {
        pt[i].FI *= -1; pt[i].SE *= -1;
    }
    mxto(ans, solve());
    cout << setprecision(10) << ans << '\n';
    return 0;
}
