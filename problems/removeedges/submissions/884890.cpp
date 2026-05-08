#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define fi first
#define se second
#define pb push_back
#define sz(a) (ll) a.size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(ll i=(ll)(a); i<(ll)(b); i++)
#define rrep(i, a, b) for(ll i=(ll)(a); i>=(ll)(b); i--)
#define vl vector<ll>
#define vpll vector<pair<ll, ll>>
#define vvl vector<vector<ll>>
#define pll pair<ll, ll>
// r

struct id{
  ll c, a, b, id;
};

struct srt {
  bool operator()(const id& A, const id& B) {
    return A.c > B.c;
  }
};

struct srt2 {
  bool operator()(const id& A, const id& B) {
    return A.c < B.c;
  }
};

ll n, m, ans;
vector<bool> take;
vl pa, val;
vector<vector<id>> adj;
priority_queue<id, vector<id>, srt> q;
priority_queue<id, vector<id>, srt2> q2;

ll findpa(ll x){
  if(pa[x]==x || pa[x]==-1) return pa[x]=x;
  return pa[x]=findpa(pa[x]);
}

void go(ll x, ll c){
  for(auto& u : adj[x]){
    if(take[u.id] || u.c>c) continue;
    take[u.id]=1;
    ans--;
    go(u.a+u.b-x, c);
  }
}

void _f(){
  cin >> n >> m;
  pa.assign(n, -1);
  val.resize(n);
  adj.assign(n, vector<id>(0));
  take.assign(m, false);
  rep(i, 0, n){
    cin >> val[i];
  }
  rep(i, 0, m){
    ll a, b, c; cin >> a >> b >> c; a--; b--;
    q.push({c, a, b, i});
    adj[a].pb({c, a, b, i});
    adj[b].pb({c, a, b, i});
  }
  ans=m;
  while(!q.empty()){
    ll a=q.top().a, b=q.top().b, c=q.top().c, x=q.top().id;
    a=findpa(a);
    b=findpa(b);
    if(a!=b){
      pa[b]=a;
      val[a]+=val[b];
    }
    if(val[a]>=c) q2.push(q.top());
    q.pop();
  }
  while(!q2.empty()){
    ll a=q2.top().a, b=q2.top().b, c=q2.top().c, x=q2.top().id;
    q2.pop();
    if(take[x]) continue;
    take[x]=1;
    ans--;
    go(a, c);
    go(b, c);
  }
  cout << ans;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int tc = 1;
  // cin >> tc;
  for (int i = 1; i <= tc; i++) {
    // cout << '#' << i << endl;
    _f();
    if (i != tc)
      cout << '\n';
  }
}