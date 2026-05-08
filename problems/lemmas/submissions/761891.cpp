#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
    
#define ll long long
#define ull unsigned long long
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INF = 1e18;

ll p[300005], m[300005];
ll nxt[300005];
bool vis[300005];

vector<ll> v;
vector<bool> seen(300005);
ll check_dfs(ll x){
    // cout << x << " " << nxt[x] << "\n";
    // cout << curans << "->";
    vis[x] = true;
    v.push_back(x); seen[x] = true;
    if (nxt[x] == -1) return m[x];

    if (seen[nxt[x]]){
        ll curans = INF;
        for (int i=v.size()-1; i>=0; i--){
            curans = min(curans, m[v[i]]);
            if (v[i] == nxt[x]) break;
        }
        
        return curans;
    }
        
    if (vis[nxt[x]]) return -INF;
    else return check_dfs(nxt[x]);
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    ll n; cin >> n;
    for (int i=1; i<=n; i++) cin >> p[i];
    for (int i=1; i<=n; i++) cin >> m[i];

    memset(nxt, -1, sizeof(nxt));
    for (int i=1; i<=n; i++){
        if (i == p[i]) continue;
        nxt[i] = p[i];
    }

    ll ans = 0;
    for (int i=1; i<=n; i++){
        if (vis[i]) continue;
        if (p[i] == i){
            ans += m[i]; vis[i] = true;
            continue;
        }

        ll res = check_dfs(i);
        if (res != -INF) ans += res;

        for (auto it : v) seen[it] = false;
        v.clear();
    }

    cout << ans;
    
    return 0;
}