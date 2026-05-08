#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct node{
  ll s, e, m;
  ll val;
  node *left, *right;
  
  node(ll _s, ll _e){
    s = _s; e = _e; m = (s+e)/2;
    val = LLONG_MAX;
    left = right = nullptr;
  }
  
  void prop(){
    if (left == nullptr){
      left = new node(s, m);
      right = new node(m+1, e);
    }
  }
  
  void upd(ll f, ll v){
    if (s == e){
      val = v;
      return;
    }
    prop();
    if (f <= m) left->upd(f, v);
    else right->upd(f, v);
    val = min(left->val, right->val);
  }
  
  ll qry(ll l, ll r){
    if (s == l && e == r) return val;
    prop();
    if (r <= m) return left->qry(l, r);
    else if (l > m) return right->qry(l, r);
    else{
      return min(left->qry(l, m), right->qry(m+1, r));
    }
  }
};

int main(){
  ll n, m;
  cin >> n >> m;
  
  ll a[n];
  vector <ll> hi;
  for (ll i = 0; i < n; ++i){
    cin >> a[i];
    hi.push_back(a[i]);
  }
  sort(hi.begin(), hi.end());
  
  auto yasuo = [&](ll x){
    return lower_bound(hi.begin(), hi.end(), x) - hi.begin();
  };
  
  ll pos[hi.size()]; memset(pos, -1, sizeof(pos));
  node* root = new node(0, hi.size()-1);
  for (ll i = 0; i < n; ++i){
    a[i] = yasuo(a[i]);
    //cout << a[i] << " ";
    pos[a[i]] = i;
    root->upd(a[i], i);
  }
  //return 0;
  
  for (ll i = 0; i < m; ++i){
    ll op, x, y;
    cin >> op >> x >> y;
    //cout << "processing operation " << i << "\n";
    if (op == 0){
      ll l = lower_bound(hi.begin(), hi.end(), x) - hi.begin();
      ll r = upper_bound(hi.begin(), hi.end(), y) - hi.begin() - 1;
      if (l > r){
        cout << -1 << "\n";
        continue;
      }
      ll ans = root->qry(l, r);
      if (ans == LLONG_MAX) ans = -1;
      cout << ans << "\n";
    }
    else{
      //swap x and y
      ll atX = a[x], atY = a[y];
      swap(pos[atX], pos[atY]);
      swap(a[x], a[y]);
      root->upd(atX, pos[atX]);
      root->upd(atY, pos[atY]);
    }
  }
}