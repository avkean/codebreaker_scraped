#include <bits/stdc++.h>
#include "Bruno.h"
using namespace std;

#define REP(i, j, k) for (int i = (j); i < (k); i++)
#define RREP(i, j, k) for (int i = (j); i >= (k); i--)

template <class T>
inline bool mnto(T &a, const T b) {return a > b ? a = b, 1 : 0;}
template <class T>
inline bool mxto(T &a, const T b) {return a < b ? a = b, 1 : 0;}

typedef unsigned long long ull;
typedef long long ll;
typedef long double ld;
#define FI first
#define SE second
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
#define ALL(x) x.begin(), x.end()
#define SZ(x) (int) x.size()
#define pb push_back
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<ii> vii;
typedef tuple<int, int, int> iii;
typedef vector<iii> viii;

#ifndef DEBUG
#define cerr if (0) cerr
#endif

const int INF = 1000000005;
const ll LINF = 4000000000000000005;
const int MAXN = 305;
const int MAXQ = 65;
const int MAXL = 64;

namespace {
    ll d[MAXN][MAXN], eid[MAXN][MAXN];
    vi blk[MAXN], nblk[MAXN];
    int typ[MAXQ];
}

void Bruno(int n, int m, int a[], int b[], long long c[], int q, int s[], int t[], int k, int u[], int l, int x[]) {
    REP (i, 0, n) {
        REP (j, 0, n) {
            d[i][j] = LINF;
            eid[i][j] = -1;
        }
        d[i][i] = 0;
    }
    REP (i, 0, m) {
        d[a[i]][b[i]] = c[i];
        eid[a[i]][b[i]] = i;
    }
    REP (i, 0, k) {
        d[a[u[i]]][b[u[i]]] = LINF;
        eid[a[u[i]]][b[u[i]]] = -1;
    }
    REP (k, 0, n) {
        REP (i, 0, n) {
            REP (j, 0, n) {
                mnto(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    REP (i, 0, q) {
        blk[0].pb(i);
    }
    ull res = 0;
    REP (i, 0, l) {
        res |= (ull) x[i] << i;
    }
    cerr << res << '\n';
    REP (i, 1, k + 1) {
        REP (j, 0, i + 1) {
            nblk[j].clear();
        }
        REP (j, 0, i) {
            auto getd = [&] (int x, int y, int i, int r = 0) {
                if (i == k) {
                    return d[x][y];
                }
                return min(LINF, d[x][a[u[i]]] + d[b[u[i]]][y] + c[u[i]] * r);
            };
            sort(ALL(blk[j]), [&] (int l, int r) {
                    ll dli = getd(s[l], t[l], i), dlj = getd(s[l], t[l], j);
                    ll dri = getd(s[r], t[r], i), drj = getd(s[r], t[r], j);
                    return dli - dlj < dri - drj;
                    });
            int id = res % (SZ(blk[j]) + 1);
            res /= SZ(blk[j]) + 1;
            REP (p, 0, id) {
                nblk[i].pb(blk[j][p]);
            }
            REP (p, id, SZ(blk[j])) {
                nblk[j].pb(blk[j][p]);
            }
        }
        REP (j, 0, i + 1) {
            blk[j] = nblk[j];
        }
    }
    REP (i, 0, k + 1) {
        cerr << i << '\n';
        for (int j : blk[i]) {
            cerr << ' ' << j << '\n';
            typ[j] = i;
        }
    }
    REP (i, 0, q) {
        cerr << i << ": " << typ[i] << '\n';
        function<void(int, int)> trace = [&] (int u, int v) {
            if (u == v) {
                return;
            }
            cerr << u << ' ' << v << '\n';
            REP (x, 0, n) {
                if (eid[u][x] == -1) {
                    continue;
                }
                if (c[eid[u][x]] + d[x][v] == d[u][v]) {
                    Answer(eid[u][x]);
                    trace(x, v);
                    return;
                }
            }
            cerr << u << ' ' << v << '\n';
            assert(0);
        };
        if (typ[i] == k) {
            trace(s[i], t[i]);
        } else {
            trace(s[i], a[u[typ[i]]]);
            Answer(u[typ[i]]);
            trace(b[u[typ[i]]], t[i]);
        }
        Answer(-1);
    }
}
