#include <bits/stdc++.h>
using namespace std;
 
#define REP(i, j, k) for (int i = (j); i < (k); i++)
#define RREP(i, j, k) for (int i = (j); i >= (k); i--)
 
template <class T>
inline bool mnto(T &a, const T b) {return a > b ? a = b, 1 : 0;}
template <class T>
inline bool mxto(T &a, const T b) {return a < b ? a = b, 1 : 0;}
 
typedef long long ll;
#define FI first
#define SE second
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
#define ALL(x) x.begin(), x.end()
#define SZ(x) (int) x.size()
#define pb push_back
typedef vector<int> vi;
typedef vector<ii> vii;
typedef vector<ll> vll;
typedef tuple<int, int, int> iii;
 
#ifndef DEBUG
#define cerr if (0) cerr
#endif
 
const int MAXN = 300005;
const int INF = 1000000005;
const ll LINF = 1000000000000000005;
const int MOD = 1000000007;

int fpow(int b, ll p) {
    int res = 1;
    while (p) {
        if (p & 1) {
            res = (ll) res * b % MOD;
        }
        b = (ll) b * b % MOD;
        p >>= 1;
    }
    return res;
}

inline int inv(int x) {
    return fpow(x, MOD - 2);
}

const int bits[10] = {0b01010, 0b01000, 0b10010, 0b11100, 0b01001, 0b10101,
    0b00110, 0b11000, 0b10111, 0b11101};

int m, pm;
ll n, k;
int x;
int c[15][15];

vector<vi> mult(vector<vi> a, vector<vi> b) {
    assert(SZ(a[0]) == SZ(b));
    vector<vi> res(SZ(a), vi(SZ(b[0])));
    REP (i, 0, SZ(a)) {
        REP (j, 0, SZ(b[0])) {
            REP (k, 0, SZ(b)) {
                res[i][j] += (ll) a[i][k] * b[k][j] % MOD;
                if (res[i][j] >= MOD) {
                    res[i][j] -= MOD;
                }
            }
        }
    }
    return res;
}

inline vi mult(vi a, vector<vi> b) {
    return mult(vector<vi>(1, a), b)[0];
}

vector<vi> fmpow(vector<vi> b, ll p) {
    assert(SZ(b) == SZ(b[0]));
    vector<vi> res(SZ(b), vi(SZ(b[0])));
    REP (i, 0, SZ(b)) {
        res[i][i] = 1;
    }
    while (p) {
        if (p & 1) {
            res = mult(res, b);
        }
        b = mult(b, b);
        p >>= 1;
    }
    return res;
}

inline int getb(int x) {
    return bits[x % 10] + (bits[x / 10] << 5);
}

vector<vi> getmat(ll k) {
    vector<vi> b(5 * m + 1, vi(5 * m + 1));
    REP (i, 0, 5 * m + 1) {
        if (i + 1 < 5 * m + 1) {
            b[i][i + 1] = 5 * m - i;
        }
        if (i > 0) {
            b[i][i - 1] = i;
        }
    }
    b = fmpow(b, k);
    vector<vi> res(pm, vi(pm));
    REP (i, 0, pm) {
        REP (j, 0, pm) {
            int pop = __builtin_popcount(getb(i) ^ getb(j));
            res[i][j] = (ll) b[0][pop] * inv(c[5 * m][pop]) % MOD;
        }
    }
    return res;
}

int main() {
    #ifndef DEBUG
    ios::sync_with_stdio(0), cin.tie(0);
    #endif
    cin >> m >> n >> k >> x;
    pm = fpow(10, m);
    REP (i, 0, 15) {
        c[i][0] = c[i][i] = 1;
        REP (j, 1, i) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            if (c[i][j] >= MOD) {
                c[i][j] -= MOD;
            }
        }
    }
    vector<vi> mat = getmat(k);
    ll times = n / k;
    mat = fmpow(mat, times);
    mat = mult(mat, getmat(n % k));
    REP (i, 0, pm) {
        cout << mat[x][i] << '\n';
    }
    return 0;
}