#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define fi first
#define se second
#define pb push_back
#define sz(a) (int) a.size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i=(int)(a); i<(int)(b); i++)
#define rrep(i, a, b) for(int i=(int)(a); i>=(int)(b); i--)
#define vl vector<int>
#define vpll vector<pair<int, int>>
#define vvl vector<vector<int>>
#define pll pair<int, int>

struct S{
  int mn, mx;
};
S e(){
  return {-1, -1};
}
S op(S a, S b) {
  if(a.mn==-1) return b;
  if(b.mn==-1) return a;
  return {min(a.mn, b.mn), max(a.mx, b.mx)};
}

struct segtree{
  vector<S> d;
  int n;
  segtree(vector<S>& v){
    n=(int)(v.size());
    d.assign((4*n)+5, e());
    build(v);
  }
  void build(vector<S>& v, int tl=0, int tr=-1, int pos=1){
    if(tr==-1) tr=n;
    if(tl==tr){
      d[pos]=v[tl];
      return;
    }
    int md=(tl+tr)/2;
    build(v, tl, md, 2*pos); build(v, md+1, tr, 2*pos+1);
    d[pos]=op(d[2*pos], d[2*pos+1]);
  }
  S find(int l, int r, int tl=0, int tr=-1, int pos=1){
    if(l>r) return e();
    if(tr==-1) tr=n;
    if(l==tl && r==tr){ return d[pos]; }
    int md=(tl+tr)/2;
    return op(find(l, min(r, md), tl, md, 2*pos), find(max(l, md+1), r, md+1, tr, 2*pos+1));
  }
  void update(int nwp, S nwx, int tl=0, int tr=-1, int pos=1){
    if(tr==-1) tr=n;
    if(tl==tr){ d[pos]=nwx; return; }
    int md=(tl+tr)/2;
    if(nwp<=md) update(nwp, nwx, tl, md, 2*pos);
    else update(nwp, nwx, md+1, tr, 2*pos+1);
    d[pos]=op(d[2*pos], d[2*pos+1]);
  }
};

void _f(){
  int n; cin >> n;
  int t; cin >> t;
  vector<S> v(n, e()); for(auto& u : v){ cin >> u.mn; u.mx=u.mn; }
  segtree seg(v);
  rep(i, 0, t){
    int op; cin >> op;
    if(op==1){
      int p, x; cin >> p >> x; p--;
      seg.update(p, {x, x});
    } else {
      int l, r; cin >> l >> r; l--; r--;
      S ans=seg.find(l, r);
      cout << ans.mx-ans.mn+1 << endl;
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