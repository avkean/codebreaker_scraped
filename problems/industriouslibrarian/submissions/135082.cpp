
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

const int INF = 1000000009;
const ll LINF = 1000000000000000005ll;
const int MAXN = 50005;
const int MOD = 1000000007;
const int BLK = 8;

int n, m;
int a[MAXN], v[MAXN];
ll ans;
vii vec[(MAXN >> BLK) + 5];

ii calc(int s, int e, int l, int r) {
    if (s > e) {
        return {0, 0};
    }
    int bl = ((l - 1) >> BLK) + 1,
        br = ((r + 1) >> BLK) - 1;
    ii res = {0, 0};
    cerr << s << ' ' << e << ' ' << l << ' ' << r << '\n';
    REP (b, bl, br + 1) {
        int x = lower_bound(ALL(vec[b]), ii{s, -1}) - vec[b].begin(),
            y = upper_bound(ALL(vec[b]), ii{e, INF}) - vec[b].begin() - 1;
        cerr << ' ' << b << ' ' << x << ' ' << y << '\n';
        if (y < x) {
            continue;
        }
        int tmp = vec[b][y].SE;
        if (x) {
            tmp -= vec[b][x - 1].SE;
            if (tmp < 0) {
                tmp += MOD;
            }
        }
        res.FI += tmp;
        if (res.FI >= MOD) {
            res.FI -= MOD;
        }
        res.SE += y - x + 1;
    }
    if (br < bl) {
        REP (i, l, r + 1) {
            if (s <= a[i] && a[i] <= e) {
                res.FI += v[i]; res.SE++;
                if (res.FI >= MOD) {
                    res.FI -= MOD;
                }
            }
        }
    } else {
        REP (i, l, bl << BLK) {
            if (s <= a[i] && a[i] <= e) {
                res.FI += v[i]; res.SE++;
                if (res.FI >= MOD) {
                    res.FI -= MOD;
                }
            }
        }
        REP (i, br + 1 << BLK, r + 1) {
            if (s <= a[i] && a[i] <= e) {
                res.FI += v[i]; res.SE++;
                if (res.FI >= MOD) {
                    res.FI -= MOD;
                }
            }
        }
    }
    return res;
}

ii fw[MAXN];
void incre(int i, int x) {
    for (; i <= n; i += i & -i) {
        fw[i].FI += x, fw[i].SE++;
        if (fw[i].FI >= MOD) {
            fw[i].FI -= MOD;
        }
    }
}
ii qry(int i) {
    ii res = {0, 0};
    for (; i > 0; i -= i & -i) {
        res.FI += fw[i].FI, res.SE += fw[i].SE;
        if (res.FI >= MOD) {
            res.FI -= MOD;
        }
    }
    return res;
}
ii qry(int s, int e) {
    ii a = qry(e), b = qry(s - 1);
    ii res = {a.FI - b.FI, a.SE - b.SE};
    if (res.FI < 0) {
        res.FI += MOD;
    }
    return res;
}

void build(int b) {
    vec[b].clear();
    REP (i, b << BLK, b + 1 << BLK) {
        vec[b].pb({a[i], v[i]});
    }
    sort(ALL(vec[b]));
    REP (j, 1, SZ(vec[b])) {
        vec[b][j].SE += vec[b][j - 1].SE;
        if (vec[b][j].SE >= MOD) {
            vec[b][j].SE -= MOD;
        }
    }
}

int main() {
#ifndef DEBUG
    ios::sync_with_stdio(0), cin.tie(0);
#endif
    cin >> n >> m;
    REP (i, 0, n) {
        cin >> a[i] >> v[i];
    }
    REP (i, 0, n) {
        ii tmp = qry(a[i] + 1, n);
        ans += tmp.FI + (ll) v[i] * tmp.SE % MOD;
        if (ans >= MOD) {
            ans -= MOD;
            if (ans >= MOD) {
                ans -= MOD;
            }
        }
        incre(a[i], v[i]);
    }
    REP (i, 0, n) {
        int b = i >> BLK;
        if ((b << BLK) != i) continue;
        build(b);
    }
    while (m--) {
        int x, y; cin >> x >> y;
        x--; y--;
        if (x > y) {
            swap(x, y);
        }
        {
            ii tmp = calc(1, a[x] - 1, x + 1, y);
            ans -= tmp.FI;
            if (ans < 0) {
                ans += MOD;
            }
            ans -= (ll) v[x] * tmp.SE % MOD;
            if (ans < 0) {
                ans += MOD;
            }
            tmp = calc(a[y] + 1, n, x + 1, y - 1);
            ans -= tmp.FI;
            if (ans < 0) {
                ans += MOD;
            }
            ans -= (ll) v[y] * tmp.SE % MOD;
            if (ans < 0) {
                ans += MOD;
            }
        }
        swap(a[x], a[y]); swap(v[x], v[y]);
        build(x >> BLK); build(y >> BLK);
        {
            ii tmp = calc(1, a[x] - 1, x + 1, y);
            ans += tmp.FI;
            if (ans >= MOD) {
                ans -= MOD;
            }
            ans += (ll) v[x] * tmp.SE % MOD;
            if (ans >= MOD) {
                ans -= MOD;
            }
            tmp = calc(a[y] + 1, n, x + 1, y - 1);
            ans += tmp.FI;
            if (ans >= MOD) {
                ans -= MOD;
            }
            ans += (ll) v[y] * tmp.SE % MOD;
            if (ans >= MOD) {
                ans -= MOD;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}

/*
5 5
1 1
2 2
3 3
4 4
5 5
1 5
1 5
2 4
5 3
1 3
*/
