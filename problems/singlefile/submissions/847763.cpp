#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct fen{
  vector <ll> bit;
  ll n;
  
  fen(ll _n){
    n = _n;
    bit.assign(n+1, 0);
  }
  
  void upd(ll f, ll v){
    while (f <= n){
      bit[f] += v;
      f += f&(-f);
    }
  }
  
  ll qry(ll f){
    ll sum = 0;
    while (f > 0){
       sum += bit[f];
       f -= f&(-f);
    }
    return sum;
  }
};

int main() 
{
    ll n;
    cin >> n;
    
    vector <ll> a(n);
    for (ll i = 0; i < n; ++i) cin >> a[i];
    
    vector <ll> sorted = a;
    sort(sorted.begin(), sorted.end());
    
    auto compress = [&](ll v){
      return lower_bound(sorted.begin(), sorted.end(), v) - sorted.begin() + 1;
    };
    
    fen fwt1(n), fwt2(n);
    
    ll l[n], r[n];
    
    for (ll i = 0; i < n; ++i){
      //l: no of elements greater than a[i] before i
      a[i] = compress(a[i]);
      l[i] = fwt1.qry(n) - fwt1.qry(a[i]);
      fwt1.upd(a[i], 1);
    }
    
    for (ll i = n-1; i >= 0; --i){
      //r: no of elements smaller than a[i] after i
      r[i] = fwt2.qry(a[i]-1);
      fwt2.upd(a[i], 1);
    }
    
    ll tot = 0;
    for (ll i = 0; i < n; ++i) tot += l[i]*r[i];
    
    cout << tot << "\n";
}