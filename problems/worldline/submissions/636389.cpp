#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;
const ll MOD = 998244353;

ll N,S[maxn];
vector<pair<ll,ll>> adj[maxn];

ll deg[maxn],topo[maxn];
void find_order(){
    queue<ll> bfs; bfs.push(1);
    for(int i=0;i<N;i++){
        ll cur = bfs.front();
        bfs.pop();
        topo[i] = cur;
        for(pair<ll,ll> child:adj[cur]) if(--deg[child.first]==0) bfs.push(child.first);
    }
}
ll num0[maxn],num1[maxn],ans[maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int u=1;u<=N;u++){
        cin >> S[u];
        for(int j=0;j<S[u];j++){
            ll v,w;cin >> v >> w;
            adj[u].push_back({v,w});
            deg[v]++;
        }
    }

    find_order();
    for(int i=N-1;i>=0;i--){
        ll cur = topo[i];
        for(int j=adj[cur].size()-1;j>=0;j--){
            ll child = adj[cur][j].first;
            ll w = adj[cur][j].second;

            num1[cur] += (w==1)+num1[child];num1[cur] %= MOD;

            ans[cur] += ans[child];ans[cur] %= MOD;
            ans[cur] += (w==1)*num0[child];ans[cur] %= MOD;
            ans[cur] += ((w==1)+num1[child])*num0[cur];ans[cur] %= MOD;

            num0[cur] += (w==0)+num0[child];num0[cur] %= MOD;
        }
    }

    cout << ans[1] << '\n';
}