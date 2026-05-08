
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
const int MAXN = 1000005;

int n, m;
ll w[MAXN];
int u[MAXN];

bool in[MAXN];
vi p;
vi vans;
ll solve() {
    ll mx = w[1], mn = w[1];
    REP (i, 2, n + 1) {
        mxto(mx, w[i]);
        mnto(mn, w[i]);
    }
    cerr << mx << ' ' << mn << '\n';
    ll res = mx - mn;
    vector<pll> rgs;
    REP (i, m + 1, n + 1) {
        if (w[u[i]] > w[i]) {
            cerr << ' ' << w[i] << ' ' << w[u[i]] << '\n';
            rgs.pb({w[i], w[u[i]]});
        }
    }
    if (rgs.empty()) {
        vi id(n, 0);
        iota(ALL(id), 1);
        sort(ALL(id), [&] (int l, int r) {
                return w[l] < w[r];
                });
        p = id;
        return res;
    }
    sort(ALL(rgs));
    vector<pll> nrgs;
    pll prv = rgs[0];
    for (auto [l, r] : rgs) {
        if (l > prv.SE) {
            nrgs.pb(prv);
            prv = {l, r};
        }
        mxto(prv.SE, r);
    }
    nrgs.pb(prv);
    rgs = nrgs;
    for (auto [l, r] : rgs) {
        res += (r - l) * 2;
    }
    ll lp = 0, dnmn = 0;
    pll upmn = {0, mx};
    reverse(ALL(rgs));
    vector<pll> stk;
    for (auto [l, r] : rgs) {
        lp -= (r - l) * 2;
        mnto(upmn, {lp + mx - l, l});
        stk.pb(upmn);
    }
    reverse(ALL(rgs));
    lp = 0;
    reverse(ALL(stk));
    dnmn = upmn.FI;
    ll boff = mn, toff = upmn.SE;
    for (auto [l, r] : rgs) {
        lp -= (r - l) * 2;
        while (!stk.empty() && stk.back().SE <= l) {
            stk.pop_back();
        }
        if (mnto(dnmn, lp + r - mn + (stk.empty() ? 0 : stk.back().FI))) {
            toff = stk.empty() ? mx : stk.back().SE;
            boff = r;
        }
    }
    res += dnmn;
    cerr << res << ' ' << boff << ' ' << toff << '\n';
    vi id(n, 0);
    iota(ALL(id), 1);
    sort(ALL(id), [&] (int l, int r) {
            return w[l] < w[r];
            });
    p.clear();
    REP (i, 1, n + 1) {
        in[i] = 0;
    }
    vi pend;
    int ptr = 0;
    if (boff != mn) {
        ptr = n;
        REP (i, 0, n) {
            if (w[id[i]] > boff) {
                ptr = i;
                break;
            }
        }
        pend.clear();
        RREP (i, ptr - 1, 0) {
            if (id[i] > m && !in[u[id[i]]]) {
                pend.pb(id[i]);
                continue;
            }
            in[id[i]] = 1;
            p.pb(id[i]);
        }
        reverse(ALL(pend));
        for (int i : pend) {
            assert(in[u[i]]);
            in[i] = 1;
            p.pb(i);
        }
    }
    for (auto [l, r] : rgs) {
        if (l >= toff) {
            break;
        }
        while (ptr < n && w[id[ptr]] < l) {
            in[id[ptr]] = 1;
            p.pb(id[ptr]);
            ptr++;
        }
        int nptr = ptr - 1;
        while (nptr + 1 < n && w[id[nptr + 1]] <= r) {
            nptr++;
        }
        pend.clear();
        RREP (i, nptr, ptr) {
            if (id[i] > m && !in[u[id[i]]]) {
                pend.pb(id[i]);
                continue;
            }
            in[id[i]] = 1;
            p.pb(id[i]);
        }
        reverse(ALL(pend));
        for (int i : pend) {
            assert(in[u[i]]);
            in[i] = 1;
            p.pb(i);
        }
        ptr = nptr + 1;
    }
    pend.clear();
    REP (i, ptr, n) {
        if (id[i] > m && !in[u[id[i]]]) {
            pend.pb(id[i]);
            continue;
        }
        in[id[i]] = 1;
        p.pb(id[i]);
    }
    reverse(ALL(pend));
    for (int i : pend) {
        assert(in[u[i]]);
        in[i] = 1;
        p.pb(i);
    }
    cerr << res << '\n';
    return res;
}

int main() {
#ifndef DEBUG
    ios::sync_with_stdio(0), cin.tie(0);
#endif
    cin >> n >> m;
    REP (i, 1, n + 1) {
        cin >> w[i];
    }
    REP (i, m + 1, n + 1) {
        cin >> u[i];
    }
    ll ans = solve();
    vans = p;
    REP (i, 1, n + 1) {
        w[i] = -w[i];
    }
    if (mnto(ans, solve())) {
        vans = p;
    }
    assert(SZ(vans) == n);
    cout << ans << '\n';
    for (int i : vans) {
        cout << i << ' ';
    }
    cout << '\n';
    return 0;
}

