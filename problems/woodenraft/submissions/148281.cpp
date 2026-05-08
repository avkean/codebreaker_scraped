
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
const int MAXN = 500005;

int n;
int a[MAXN];
int occ[MAXN];
ll dv[MAXN];
int mx;
ll ans;

int main() {
#ifndef DEBUG
    ios::sync_with_stdio(0), cin.tie(0);
#endif
    cin >> n;
    REP (i, 0, n) {
        cin >> a[i];
        occ[a[i]]++;
        mxto(mx, a[i]);
    }
    REP (i, 1, mx + 1) {
        occ[i] += occ[i - 1];
    }
    REP (i, 2, mx + 1) {
        for (int j = i; j <= mx; j += i) {
            dv[i] += (ll) (occ[min(j + i - 1, mx)] - occ[j - 1]) * (j / i);
        }
    }
    int x = mx;
    int mxy = mx;
    REP (y, 2, mx + 1) {
        ll cnt = 0;
        for (int l = y; l <= mx; l += y) {
            cnt += (ll) (occ[min(l + y - 1, mx)] - occ[l - 1]) * (l / y);
            if (cnt >= 2) {
                cnt = 2;
                break;
            }
        }
        if (cnt < 2) {
            mxy = y - 1;
            break;
        }
    }
    REP (x, 2, mx + 1) {
        int lo = 1, hi = mxy, y;
        while (lo < hi) {
            y = lo + hi + 1 >> 1;
            int cnt = 0;
            for (int l = y % x, r = x - 1; l <= mx; l += x, r += x) {
                if (r < y) {
                    continue;
                }
                int delta = occ[min(r, mx)] - occ[max(l, y) - 1];
                cnt += delta;
                if (cnt >= 2) {
                    cnt = 2;
                    break;
                }
            }
            bool can = 0;
            for (int l = (2 * y) % x, r = x - 1; l <= mx; l += x, r += x) {
                if (r < 2 * y) {
                    continue;
                }
                int delta = occ[min(r, mx)] - occ[max(l, 2 * y) - 1];
                if (delta) {
                    can = 1;
                    break;
                }
            }
            ll layers = dv[x] - (y / x + 1) * 2 + cnt;
            mxto(layers, dv[x] - (2 * y / x + 1) + can);
            if (layers >= y) {
                mxto(ans, (ll) x * y);
                lo = y;
            } else {
                hi = y - 1;
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
