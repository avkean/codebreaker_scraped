#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
using tll = tuple<ll, ll, ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i))
#define INF LLONG_MAX/4
#define MOD 1000000007LL

vector<vector<pll>> adj;
vector<ll> height;
vector<ll> stsize; 
vector<ll> cost;
vector<ll> ans;
vector<ll> p;
void dfssize(ll u, ll par){
        stsize[u] += p[u];
        for (auto [v, w] : adj[u]){
                if (v != par){
                        dfssize(v, u);
                        stsize[u] += stsize[v];
                }
        } 
}
void dfscost(ll u, ll par){
        for(auto [v, w] : adj[u]){
                if (v != par){
                        dfscost(v, u);
                        cost[u] += cost[v] + stsize[v]*w;
                }
        }
}

void dfs(ll u, ll par, ll sump){
        if (par == -1) ans[u] = cost[u];
        for (auto [v, w] : adj[u]){
                if (v != par){
                        ans[v] = ans[u] - stsize[v]*w + (sump - stsize[v])*w;
                        dfs(v, u, sump);
                }
        }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n; cin >> n;
    adj.resize(n);
    stsize.assign(n, 0);
    cost.assign(n, 0);
    ans.assign(n, 0);
    p.resize(n);
    ll e = n-1;
    ll sump = 0;
    REP(i, 0, n-1) {
        cin >> p[i];
        sump += p[i];
    }
    while(e--){
        ll u, v, w; cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    dfssize(0, -1);
    dfscost(0, -1);
    dfs(0, -1, sump);

    for (auto i : ans) cout << i << " ";


}