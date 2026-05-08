#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 3e5+5;

ll N,R,E,c[maxn],s[maxn];
vector<pair<ll,ll>> adj[maxn];
bool rem[maxn],vis[maxn];
priority_queue<array<ll,4>,vector<array<ll,4>>,greater<array<ll,4>>> pq;

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> R >> E;
    while(R--){
        ll u,v,d;cin >> u >> v >> d;
        adj[u].push_back({v,d});
        adj[v].push_back({u,d});
    }
    for(int i=1;i<=E;i++) cin >> c[i] >> s[i];

    for(int i=0;i<=E;i++) pq.push({s[i],c[i],rem[i]^1,i});
    while(!pq.empty()){
        ll m = pq.top()[0];
        ll cur = pq.top()[1];
        ll exp = pq.top()[3];
        pq.pop();

        if(vis[cur]) continue;
        vis[cur] = true;
        rem[exp] = true;
        for(auto& [nei,d]:adj[cur]) pq.push({m+d,nei,rem[exp]^1,exp});
    }

    ll ans = E;
    for(int i=1;i<=E;i++) ans -= rem[i];
    cout << ans << '\n';
}