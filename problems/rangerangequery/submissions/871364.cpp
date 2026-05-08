#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct node{
  ll s, e, m;
  ll mx, mn;
  node *left, *right;
  node(ll _s, ll _e){
    s = _s; e = _e; m = (s+e)/2;
    mx = 0; mn = 0;
    left = right = nullptr;
  }
  void pr(){
    if (left == nullptr){
      left = new node(s, m);
      right = new node(m+1, e);
    }
  }
  void u(ll f, ll v){
    if (s == e){
      mx = v; mn = v;
      return;
    }
    pr();
    if (f <= m) left->u(f, v);
    else right->u(f, v);
    mx = max(left->mx, right->mx);
    mn = min(left->mn, right->mn);
  }
  pair <ll, ll> q(ll l, ll r){
    if (s == l && e == r) return {mx, mn};
    pr();
    if (r <= m) return left->q(l, r);
    else if (l > m) return right->q(l, r);
    else{
      auto [lb, ls] = left->q(l, m);
      auto [rb, rs] = right->q(m+1, r);
      return {max(lb, rb), min(ls, rs)};
    }
  }
};

int main(){
	ll n, q;
	cin >> n >> q;
	node* root = new node(1, n); ll num;
	for (ll i = 1; i <= n; ++i){
	  cin >> num;
	  root->u(i, num);
	}
	while (q--){
	  ll op;
	  cin >> op;
	  if (op == 1){
	    ll x, v;
	    cin >> x >> v;
	    root->u(x, v);
	  }
	  else{
	    ll l, r;
	    cin >> l >> r;
	    auto [a1, a2] = root->q(l, r);
	    cout << a1-a2+1 << "\n";
	  }
	}
}