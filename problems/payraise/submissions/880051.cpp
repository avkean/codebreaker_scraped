#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define ll long long

const ll MAX = 1e6;
vector<vector<ll>>adj(MAX);
vector<ll>seg(4*MAX);
ll in[MAX], out[MAX], s[MAX];
ll n;

void push(ll v){
    if(!seg[v])return;
    seg[v*2]+=seg[v];
    seg[v*2+1]+=seg[v];
    seg[v]=0;
}

void update(ll v, ll tl, ll tr, ll l, ll r, ll val){
    if(l>r)return;
    if(tl==tr){
        seg[v]+=val;
        return;
    }
    if(l<=tl && tr<=r){
        seg[v]+=val;
        return;
    }
    push(v);
    ll tm = tl + tr>>1;
    update(v*2, tl, tm, l, min(tm,r), val);
    update(v*2+1, tm+1, tr, max(tm+1,l), r, val);
}
ll query(ll v, ll tl, ll tr, ll pos){
    if(tl==tr)return seg[v];
    push(v);
    ll tm = tl + tr>>1;
    if(pos<=tm)return query(v*2, tl, tm, pos);
    else return query(v*2+1, tm+1, tr, pos);
}

int idx=0;
ll dfs(ll x, ll time){
    update(1, 0, n-1, idx, idx, s[x]);
    idx++;
    in[x]=time;
    for(ll i:adj[x]){
        time=dfs(i, time+1);
    }
    return out[x]=time;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll q;cin>>n>>q;
    for(ll i=0;i<n;i++){
        ll p;cin>>p;
        if(i==0)continue;
        adj[p].pb(i);
    }
    for(ll i=0;i<n;i++)cin>>s[i];
    dfs(0, 0);
    // for(ll i=0;i<n;i++)cout<<query(1, 0, n-1, i)<<" ";cout<<endl;
    while(q--){
        ll a;cin>>a;
        if(a==0){
            ll x,d;cin>>x>>d;
            update(1, 0, n-1, in[x], out[x], d);
        }
        else{
            ll x;cin>>x;
            cout<<query(1, 0, n-1, in[x])<<endl;
        }
        // for(ll i=0;i<n;i++)cout<<query(1, 0, n-1, i)<<" ";cout<<endl;
    }
}   