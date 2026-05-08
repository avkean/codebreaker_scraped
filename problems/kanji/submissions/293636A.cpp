#include <bits/stdc++.h>
#include "Anna.h"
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

// ceil(log2(61*31^2*21^3*16^4*13^5)) = 64!!!
namespace {
    ll d[MAXN][MAXN];
    vi blk[MAXN], nblk[MAXN];
}

void Anna(int n, int m, int a[], int b[], ll c[], int q, int s[], int t[], int k, int u[]) {
    REP (i, 0, n) {
        REP (j, 0, n) {
            d[i][j] = LINF;
        }
        d[i][i] = 0;
    }
    REP (i, 0, m) {
        d[a[i]][b[i]] = c[i];
    }
    REP (i, 0, k) {
        d[a[u[i]]][b[u[i]]] = LINF;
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
    ull prod = 1;
    ull res = 0;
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
            int id = -1;
            REP (p, 0, SZ(blk[j]) + 1) {
                if (p == SZ(blk[j]) || getd(s[blk[j][p]], t[blk[j][p]], i, 1) >=
                        getd(s[blk[j][p]], t[blk[j][p]], j, 1)) {
                    id = p;
                    break;
                }
            }
            res += prod * id;
            prod *= SZ(blk[j]) + 1;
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
	int mxl = -1;
	RREP (i, MAXL - 1, 0) {
		if (res >> i & 1) {
			mxl = i;
			break;
		}
	}
    REP (i, 0, mxl + 1) {
        Tap(res >> i & 1);
    }
	Tap(0);
	Tap(0);
}
