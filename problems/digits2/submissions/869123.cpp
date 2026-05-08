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
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m, k;
    cin >> n >> m >> k;

    vector<ll> a(m), c(m);
    rep(i, 0, m) cin >> a[i];
    rep(i, 0, m) cin >> c[i];

    string x; cin >> x;
    vector<string> v(n);
    rep(i, 0, n) cin >> v[i];

    int s = 1;
    rep(i, 0, m) s *= k;

    vector<int> pw(m);
    pw[m - 1] = 1;
    for(int i = m - 2; i >= 0; i--) pw[i] = pw[i + 1] * k;

    auto f = [&](const string& t) {
        int id = 0;
        for (int i = 0; i < m; i++) id = id * k + (t[i] - '0');
        return id;
    };

    vector<vector<int>> add(m, vector<int>(m, 0));
    vector<vector<ll>> cost(m, vector<ll>(m, 0));

    for (int l = 0; l < m; l++) {
        for (int r = l; r < m; r++) {
            int d = 0;
            for (int i = l; i <= r; i++) d += a[i] * pw[i];
            add[l][r] = d;
            cost[l][r] = c[l] + c[r];
        }
    }

    vector<ll> dist(s, inf);
    int st = f(x);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    dist[st] = 0;
    pq.emplace(0, st);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;

        rep(l, 0, m) {
            rep(r, l, m) {
                int nxt = u - add[l][r];

                for (int i = l; i <= r; i++) {
                    int dig = (u / pw[i]) % k;
                    if (dig < a[i]) nxt += k * pw[i];
                }

                ll nd = d + cost[l][r];
                if (nd < dist[nxt]) {
                    dist[nxt] = nd;
                    pq.emplace(nd, nxt);
                }
            }
        }
    }

    rep(i, 0, n) {
        int id = f(v[i]);
        if (dist[id] == inf) cout << -1 << nl;
        else cout << dist[id] << nl;
    }

}
/*


*/