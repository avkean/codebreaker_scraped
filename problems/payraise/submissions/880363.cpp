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

#define S ll
S e(){ return 0; }
S op(S a, S b){ return a+b; }

struct segtree{
  int n; vector<S> d;
  void pre(vector<S>& v){
    n=sz(v);
    d.assign(4*n+2, e());
    build(v);
  }
  void build(vector<S>& v, int tp=1, int tl=0, int tr=-1){
    if(tr==-1) tr=n-1;
    if(tl==tr){
      d[tp]=v[tl];
      return;
    }
    int md=(tl+tr)/2;
    build(v, 2*tp, tl, md);
    build(v, 2*tp+1, md+1, tr);
    d[tp]=op(d[2*tp], d[2*tp+1]);
  }
  void update(int p, S nw, int tp=1, int tl=0, int tr=-1){
    if(tr==-1) tr=n-1;
    if(tl==tr){
      d[tp]+=nw;
      return;
    }
    int md=(tl+tr)/2;
    if(p<=md) update(p, nw, 2*tp, tl, md);
    else update(p, nw, 2*tp+1, md+1, tr);
    d[tp]=op(d[2*tp], d[2*tp+1]);
  }
  S find(int l, int r, int tp=1, int tl=0, int tr=-1){
    if(tr==-1) tr=n-1;
    if(l==tl && r==tr) return d[tp];
    if(r<tl || l>tr || l>r) return e();
    int md=(tl+tr)/2;
    return op(find(l, min(md, r), tp*2, tl, md), find(max(md+1, l), r, tp*2+1, md+1, tr));
  }
};

int ti=0;
vpll t;
vvl c;

void go(int x){
  t[x].fi=ti;
  ti++;
  for(auto& u : c[x]){
    go(u);
  }
  t[x].se=ti;
  ti++;
}

void _f(){
  int n, q; cin >> n >> q;
  vl p(n), s(n); c.assign(n, vl(0));
  t.resize(n);
  int x; cin >> x;
  rep(i, 1, n){
    cin >> x;
    c[x].pb(i);
  }
  for(auto& u : s) cin >> u;
  go(0);
  vl ss(ti+2, 0);
  segtree seg;
  seg.pre(ss);
  int op, y;
  rep(tc, 0, q){
    cin >> op >> x;
    if(op==0){
      cin >> y;
      seg.update(t[x].fi, y);
      seg.update(t[x].se+1, (y*(-1LL)));
    } else {
      cout << seg.find(0, t[x].se)+s[x] << endl;
    }
  }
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