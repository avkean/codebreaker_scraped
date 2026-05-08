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
typedef tuple<int, int, int, int> iiii;
#define ALL(_a) _a.begin(), _a.end()
#define SZ(_a) (int) _a.size()
#define pb push_back
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<ii> vii;
typedef vector<iii> viii;
typedef vector<iiii> viiii;
 
#ifndef DEBUG
#define cerr if (0) cerr
#endif
 
const int INF = 1000000005;
const ll LINF = 1000000000000000005;
const int MAXN = 200005;
const int MAXL = 31;
 
int q;
set<iii> st;
int ans[MAXN];
 
struct xorbs {
    int bs[MAXL];
    vi hist;
    xorbs() {
        memset(bs, 0, sizeof bs);
        hist.clear();
    }
    bool insert(int x) {
        RREP (i, MAXL - 1, 0) {
            if (x >> i & 1 ^ 1) {
                continue;
            }
            if (bs[i]) {
                x ^= bs[i];
            } else {
                bs[i] = x;
                hist.pb(i);
                return 1;
            }
        }
        hist.pb(-1);
        return 0;
    }
    void unroll() {
        assert(!hist.empty());
        int x = hist.back(); hist.pop_back();
        if (x != -1) {
            bs[x] = 0;
        }
    }
} root;
 
int tot;
void dnc(viii vec, int lo, int hi) {
    int mid = lo + hi >> 1;
    viii lft, rht;
    for (auto [x, s, e] : vec) {
        if (lo >= s && hi <= e) {
            root.insert(x);
            tot ^= x;
            continue;
        }
        if (s <= mid) {
            lft.pb({x, s, e});
        }
        if (e > mid) {
            rht.pb({x, s, e});
        }
    }
    if (lo == hi) {
        xorbs alt = xorbs();
        REP (i, 0, MAXL) {
            int x = root.bs[i];
            if (x) {
                REP (j, 0, MAXL) {
                    if ((tot >> j & 1) && (x >> j & 1)) {
                        x ^= 1 << j;
                    }
                }
                alt.insert(x);
            }
        }
        int res = 0;
        RREP (i, MAXL - 1, 0) {
            if (tot >> i & 1) {
                continue;
            }
            if ((res >> i & 1 ^ 1) && alt.bs[i]) {
                res ^= alt.bs[i];
            }
        }
        RREP (i, MAXL - 1, 0) {
            if (tot >> i & 1) {
                ans[lo] += 1 << i;
            } else if (res >> i & 1) {
                ans[lo] += 1 << i + 1;
            }
        }
    } else {
        dnc(lft, lo, mid);
        dnc(rht, mid + 1, hi);
    }
    for (auto [x, s, e] : vec) {
        if (lo >= s && hi <= e) {
            tot ^= x;
            root.unroll();
        }
    }
}
 
int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    cin >> q;
    REP (i, 1, q + 1) {
        int t, x; cin >> t >> x;
        if (t == 0) {
            st.insert({x, q, i});
        } else {
            auto ptr = st.upper_bound({x, INF, INF});
            assert(ptr != st.begin());
            ptr = prev(ptr);
            assert(get<0>(*ptr) == x && get<1>(*ptr) == q);
            auto [_, r, l] = *ptr;
            st.erase(ptr);
            st.insert({x, i - 1, l});
        }
    }
    viii vec;
    for (auto [x, r, l] : st) {
        vec.pb({x, l, r});
    }
    dnc(vec, 1, q);
    REP (i, 1, q + 1) {
        cout << ans[i] << '\n';
    }
    return 0;
}
