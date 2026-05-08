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

void No(){ cout << "No"; }
void Yes(){ cout << "Yes"; }
void Br(){ cout << '\n'; }

vl p;

ll findp(ll x){
  if(p[x]==-1 || p[x]==x) return x;
  return p[x]=findp(p[x]);
}

void _f(){
  ll n, m; cin >> n >> m;
  p.assign(n, -1);
  vector<bool> okay(n, 0);
  vector<pair<ll, pair<ll, ll>>> srt;
  rep(i, 0, n){
    ll x; cin >> x;
    srt.pb({x, {i, -1}});
  }
  rep(i, 0, m){
    ll a, b, c; cin >> a >> b >> c;
    srt.pb({c, {a, b}});
  }
  ll ans=0;
  sort(all(srt));
  rep(i, 0, n+m){
    if(srt[i].se.se==-1){
      if(okay[findp(srt[i].se.fi)]) continue;
      okay[findp(srt[i].se.fi)]=1;
      ans+=srt[i].fi;
    } else {
      ll a=findp(srt[i].se.fi), b=findp(srt[i].se.se);
      if((okay[a] && okay[b]) || a==b) continue;
      if(okay[a]){
        p[b]=a;
      } else {
        p[a]=b;
      }
      ans+=srt[i].fi;
    }
  }
  cout << ans;
}

int main(){
  int tc = 1;
  // cin >> tc;
  for (int i = 1; i <= tc; i++) {
    // cout << '#' << i << endl;
    _f();
    if (i != tc)
      cout << endl;
  }
}