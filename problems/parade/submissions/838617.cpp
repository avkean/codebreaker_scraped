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
// #define sz(a) ((int) (a).size())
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

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n; cin >> n;
    vector<ll> q(n);
    rep(i, 0, n) cin >> q[i];
    ll tot = accumulate(all(q), 0LL);

    vector<vector<pll>> adj(n);
    rep(i, 0, n - 1) {
        ll a, b, x;
        cin >> a >> b >> x;
        adj[a].emplace_back(b, x);
        adj[b].emplace_back(a, x);
    }

    vector<ll> sz(n), dp(n); //size of subtree incl itself, sum of stuff from subtree to itself
    auto dfs1 = [&](auto self, int u, int p) ->void {
        for(auto [v, x] : adj[u]) {
            if (v == p) continue;
            self(self, v, u);
        }

        sz[u] = q[u];
        for (auto [v, x] : adj[u]) {
            if (v != p) {
                sz[u] += sz[v];
                dp[u] += dp[v] + sz[v] * x;
            }
        }
    };
    dfs1(dfs1, 0, -1);

    vector<ll> ans(n);
    ans[0] = dp[0];

    auto dfs2 = [&](auto self, int u, int p) -> void{
        for (auto [v, x] : adj[u]) {
            if (v == p) continue;

            // stuff from subtree to it
            // all to u, nothing from subtree of v
            // other ppl traveling the distance
            ans[v] = dp[v] + (ans[u] - dp[v] - sz[v] * x) + (tot - sz[v]) * x;
        }
        for (auto [v, x] : adj[u]) {
            if (v != p) {
                self(self, v, u);
            }
        }
    };
    dfs2(dfs2, 0, -1);

    for (auto i : ans) cout << i << " ";

}
/*

*/