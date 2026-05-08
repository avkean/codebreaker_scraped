#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;
const ll maxk = 55;

ll N,M,K,S,p[maxn];
vector<pair<ll,ll>> adj[maxn];
vector<ll> pos[maxk];
bool hav[maxn][maxk];
priority_queue<array<ll,3>,vector<array<ll,3>>,greater<array<ll,3>>> pq;
ll cnt[maxn],ans[maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> M >> K >> S;
    for(int i=1;i<=N;i++) cin >> p[i];
    while(M--){
        ll a,b,w;cin >> a >> b >> w;
        adj[a].push_back({b,w});
        adj[b].push_back({a,w});
    }
    for(int i=1;i<=N;i++){
        pq.push({0,i,p[i]});
    }
    while(!pq.empty()){
        ll m = pq.top()[0];
        ll cur = pq.top()[1];
        ll mat = pq.top()[2];
        pq.pop();

        if(hav[cur][mat]) continue;
        if(cnt[cur]==S) continue;
        hav[cur][mat] = true;
        cnt[cur]++;
        ans[cur] += m;
        for(auto [nei,w]:adj[cur]){
            if(!hav[nei][mat] && cnt[nei]<S){
                pq.push({m+w,nei,mat});
            }
        }
    }
    for(int i=1;i<=N;i++) cout << ans[i] << '\n';
}
