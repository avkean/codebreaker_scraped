#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 5005;

ll N,M,T;
vector<pair<ll,ll>> adj[maxn];
ll deg[maxn];
array<ll,3> dp[maxn][maxn];
queue<ll> topo;

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> M >> T;
    while(M--){
        ll u,v,t;cin >> u >> v >> t;
        adj[u].push_back({v,t});
        deg[v]++;
    }
    memset(dp,-1,sizeof(dp));
    dp[1][1] = {0,-1,-1};
    for(int i=1;i<=N;i++) if(deg[i]==0) topo.push(i);
    while(!topo.empty()){
        ll cur = topo.front();
        topo.pop();
        for(auto& [nei,d]:adj[cur]){
            for(int i=1;i<=N;i++) if(dp[cur][i][0]!=-1){
                if(dp[cur][i][0]+d>T) continue;
                if(dp[nei][i+1][0]==-1){
                    dp[nei][i+1] = {dp[cur][i][0]+d,cur,i};
                }
                else if(dp[nei][i+1][0]>dp[cur][i][0]+d){
                    dp[nei][i+1] = {dp[cur][i][0]+d,cur,i};
                }
            }
            if(--deg[nei]==0) topo.push(nei);
        }
    }

    for(int ans=N;ans>0;ans--){
        if(dp[N][ans][0]!=-1){
            cout << ans << '\n';
            ll cur = N,j = ans;
            vector<ll> ans2;
            while(true){
                ans2.push_back(cur);
                ll tmp = cur;
                if(dp[tmp][ans][1]==-1) break;
                cur = dp[tmp][ans][1];
                j = dp[tmp][ans][2];
                --ans;
            }
            reverse(ans2.begin(),ans2.end());
            for(ll i:ans2) cout << i << ' ';
            cout << '\n';
            return 0;
        }
    }
}