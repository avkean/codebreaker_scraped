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


    int n; ll m;
    cin >> n >> m;

    vector<ll> a(n);
    rep(i, 0, n) {
        cin >> a[i];
    }

    vector<vector<int>> adj(n);
    rep(i, 0, n - 1) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    //dp0: edge from u to par is not counted in the smaller half
    //dp1: edge is counted in smaller half
    vector<ll> dp0(n, -inf), dp1(n, -inf);
    vector<ll> pen(n);
    rep(i, 0, n) {
        pen[i] = m - a[i];
    }

    auto dfs = [&](auto self, int u, int p) -> void{
        ll cur = 0;
        vector<ll> add;

        for(auto v: adj[u]) {
            if (v == p) continue;
            self(self, v, u);

            ll c0 = max(dp0[v] + m, dp1[v] + a[v]);
            ll c1 = max(dp0[v] + a[u], dp1[v] + min(a[u], a[v]));

            cur += c0;
            add.pb(c1 - c0);
        }
        sort(all(add), greater<ll>());

        vector<ll> pref(sz(add) + 1, 0);
        rep(i, 0, sz(add)) {
            pref[i + 1] = pref[i] + add[i];
        }

        auto calc = [&](int req) -> ll {
            if (req > sz(add)) return -inf;

            int take = 0;
            while (take < sz(add) && add[take] > 0) take++;
            take = max(take, req);

            return cur + pref[take];
        };

        int req = sz(adj[u]) / 2 + 1;
        dp0[u] = calc(req);
        if (u != 0) dp1[u] = calc(req - 1);
    };

    dfs(dfs, 0, -1);
    cout << dp0[0] << nl;
}
/*


*/