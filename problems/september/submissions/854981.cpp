#include "september.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;

vector<ll> adj[maxn];
ll cnt[maxn],l[maxn],r[maxn];
vector<pair<ll,ll>> rng,rng2;
bool daybreak[maxn];

void dfs(ll x){
    for(ll child:adj[x]){
        dfs(child);
        r[x] = max(r[x],r[child]);
    }
}

int solve(int N, int M, std::vector<int> F, std::vector<std::vector<int>> S) {
    for(int i=0;i<N;i++) adj[i].clear();
    for(int i=1;i<N;i++){
        adj[F[i]].push_back(i);
    }
    rng.clear();
    rng2.clear();
    fill(cnt,cnt+N+1,0);
    fill(daybreak,daybreak+N+1,true);


    for(int j=0;j<N;j++){
        for(int i=0;i<M;i++){
            cnt[S[i][j]]++;
            if(cnt[S[i][j]]==1) l[S[i][j]] = j;
            if(cnt[S[i][j]]==M) r[S[i][j]] = j;
        }
    }
    dfs(0);

    for(int j=1;j<N;j++) rng.push_back({l[j],r[j]});
    sort(rng.begin(),rng.end());
    for(int j=0;j<rng.size();j++){
        if(rng2.empty() || rng2.back().second<rng[j].first){
            rng2.push_back(rng[j]);
        }
        else{
            rng2.back().second = max(rng2.back().second,rng[j].second);
        }
    }
	return rng2.size();
    for(auto [l,r]:rng2){
        for(int i=l+1;i<=r;i++) daybreak[i] = false;
    }


    ll ans = 0;
    for(int i=1;i<N;i++) ans += daybreak[i];
	return ans;
}