#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)


typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 5e5+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

#ifdef _WIN32
#define get_c getchar
#else
#define get_c getchar_unlocked
#endif

inline long long read() {
    long long x = 0;
    int sign = 1;
    char ch = get_c();

    // skip non-digit, but remember '-'
    while (ch != '-' && (ch < '0' || ch > '9')) ch = get_c();

    if (ch == '-') {
        sign = -1;
        ch = get_c();
    }

    while (ch >= '0' && ch <= '9') {
        x = (x << 3) + (x << 1) + (ch - '0');
        ch = get_c();
    }
    return x * sign;
}

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll n, q;
    n = read(); q = read();
    
    vector<ll> v(n), e(n), c(n);
    rep(i, 0, n) v[i] = read();
    rep(i, 0, n) e[i] = read();
    rep(i, 0, n) c[i] = read();

    vector<ll> pa(n + 1), pb(n + 1), pc(n + 1);
    rep(i, 1, n + 1) {
        pa[i] = pa[i - 1] + (v[i - 1] * c[i - 1]);
        pb[i] = pb[i - 1] + (v[i - 1] * e[i - 1]);
        pc[i] = pc[i - 1] + (c[i - 1] * e[i - 1]);
    }
    
    vector<ll> la(n + 1), lb(n + 1), lc(n + 1);
    vector<ll> ha(n + 1), hb(n + 1), hc(n + 1);

    rep(i, 1, n + 1) {
        la[i] = min(la[i - 1], pa[i]);
        lb[i] = min(lb[i - 1], pb[i]);
        lc[i] = min(lc[i - 1], pc[i]);
    }
    ha[n] = pa[n]; hb[n] = pb[n]; hc[n] = pc[n];
    for (int i = n - 1; i >= 1; i--) {
        ha[i] = max(ha[i + 1], pa[i]);
        hb[i] = max(hb[i + 1], pb[i]);
        hc[i] = max(hc[i + 1], pc[i]);
    }

    while (q--) {
        ll k; k = read();
        ll lo = n + 1, hi = 0;
        while (k--) {
            ll x; x = read();
            lo = min(lo, x);
            hi = max(hi, x);
        }

        ll ans = -inf;
        ans = max(ans, ha[hi] - la[lo - 1]);
        ans = max(ans, hb[hi] - lb[lo - 1]);
        ans = max(ans, hc[hi] - lc[lo - 1]);
        cout << ans << " ";
    }
    


}
/*

*/