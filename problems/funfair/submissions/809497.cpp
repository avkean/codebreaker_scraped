//brute
#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;

ll N;
vector<ll> adj[maxn];
ll dep[maxn];

void dfs(ll x,ll p){
    dep[x] = 1;
    for(ll child:adj[x]) if(child!=p){
        dfs(child,x);
        dep[x] = max(dep[x],dep[child]+1);
    }
}

ll ans[maxn],m1[maxn],dep2[maxn];
void dfs2(ll x,ll p){
    dep[x] = 1;
    m1[x] = x;
    dep2[x] = -1;
    for(ll child:adj[x]){
        if(dep[child]+1>dep[x]){
            dep2[x] = dep[x];
            dep[x] = dep[child]+1;
            m1[x] = child;
        }
        else if(dep[child]+1>dep2[x]){
            dep2[x] = dep[child]+1;
        }
    }
    ans[x] = dep[x];
    for(ll child:adj[x]) if(child!=p){
        ll tmp = dep[x];
        if(child==m1[x]) dep[x] = dep2[x];
        dfs2(child,x);
        dep[x] = tmp;
    }
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=1;i<N;i++){
        ll a,b;cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1,-1);
    dfs2(1,-1);
    for(int i=1;i<=N;i++) cout << ans[i] << '\n';
}
