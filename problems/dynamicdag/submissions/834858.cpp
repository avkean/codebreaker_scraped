#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i)) // returns 2^i
#define INF LLONG_MAX/4

vector<vll> adj;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, q; cin >> n >> q;
    adj.resize(n+1);
    vector<bool> canreach(n+1, false);
    canreach[1] = true;
    while(q--){
        ll type; cin >> type;
        if (type == 1){
            ll u, v; cin >> u >> v;
            adj[u].push_back(v);
            if (canreach[v]) continue;
            if (canreach[u]){
                canreach[v] = true;
                queue<ll> q;
                q.push(v);
                while (!q.empty()){
                    ll node = q.front();
                    q.pop();
                    for (auto nei : adj[node]){
                        if (!canreach[nei]) {
                            canreach[nei] = true;
                            q.push(nei);
                        }
                    }
                }
            }
        }
        if (type == 2){
            ll x; cin >> x;
            if (canreach[x]) cout << "YES" << '\n';
            else cout << "NO" << '\n';
        }
        
    }
    
    
}