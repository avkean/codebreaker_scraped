#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;
struct line{
  ll m,c;
  line(){
      m=0,c=LLONG_MAX;
  }
  line(ll _m, ll _c){
      m=_m;
      c=_c;
  }
  ll operator ()(ll x){
      return m*x+c;
  }
};
struct node{
  ll s,e,m;
  line val;
  node *l,*r;
  node(ll _s, ll _e){
      s=_s;
      e=_e;
      m=(s+e)>>1;
      l= nullptr,r= nullptr;
  }
  void create(){
      l=new node(s,m);
      r=new node(m+1,e);
  }
  void reset(){
    val.m = 0;
    val.c = LLONG_MAX;
    if(l!=nullptr){
        l->reset();
        r->reset();
    }
  }
  void upd(line a){
      if (a(s)<val(s)) swap(a,val);
      if (val(e)<a(e)) return;
      if (s==e) return;
      if (l==nullptr){
          create();
      }
      if (val(m)<a(m)){
          r->upd(a);
      } else{
          swap(a,val);
          l->upd(a);
      }
  }
  ll query(ll p){
      if (s==e) return val(p);
      if (l==nullptr) return val(p);
      if (p<=m) return min(val(p),l->query(p));
      return min(val(p),r->query(p));
  }
}*groot = new node(0,maxn);


ll N,M,K;
vector<pair<ll,ll>> adj[maxn];
ll dist[21][maxn];
priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>> pq;
ll ans[maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> M >> K;
    for(int i=0;i<M;i++){
        ll u,v,t;cin >> u >> v >> t;
        adj[u].push_back({v,t});
        adj[v].push_back({u,t});
    }
    fill(dist[0]+1,dist[0]+N+1,LLONG_MAX);
    fill(ans+1,ans+N+1,LLONG_MAX);
    pq.push({0,1});
    while(!pq.empty()){
        ll curd = pq.top().first;
        ll cur = pq.top().second;
        pq.pop();
        if(dist[0][cur]<=curd) continue;
        dist[0][cur] = curd;
        for(auto [nei,d]:adj[cur]) pq.push({curd+d,nei});
    }
    for(int i=2;i<=N;i++) ans[i] = min(ans[i],dist[0][i]);

    for(int lay=1;lay<=K;lay++){
        /*for(int i=1;i<=N;i++){
            dist[lay][i] = LLONG_MAX;
            for(int j=1;j<=N;j++){
                if(dist[lay-1][j]==LLONG_MAX) continue;
                dist[lay][i] = min(dist[lay][i],dist[lay-1][j]+(i-j)*(i-j));
            }
        }*/
        groot->reset();
        for(ll i=1;i<=N;i++){
            if(dist[lay-1][i]==LLONG_MAX) continue;
            groot->upd(line(-2*i,dist[lay-1][i]+i*i));
        }
        for(ll i=1;i<=N;i++){
            dist[lay][i] = groot->query(i)+i*i;
        }


        for(int i=1;i<=N;i++){
            pq.push({dist[lay][i],i});
            dist[lay][i] = LLONG_MAX;
        }
        while(!pq.empty()){
            ll curd = pq.top().first;
            ll cur = pq.top().second;
            pq.pop();
            if(dist[lay][cur]<=curd) continue;
            dist[lay][cur] = curd;
            for(auto [nei,d]:adj[cur]) pq.push({curd+d,nei});
        }
        for(int i=2;i<=N;i++) ans[i] = min(ans[i],dist[lay][i]);
    }
    for(int i=2;i<=N;i++) cout << ans[i] << ' ';
}