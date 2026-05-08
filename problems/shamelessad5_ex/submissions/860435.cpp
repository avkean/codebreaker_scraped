#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 1000000007
struct fen{
  vector <ll> bit;
  ll n;
  
  fen(ll _n){
    n = _n;
    bit = vector <ll>(n+1, 0);
  }
  
  void upd(ll f, ll v){
    while (f <= n){
      bit[f] = (bit[f] + v%mod)%mod;
      f += f&(-f);
    }
  }
  
  ll qry(ll f){
    ll sum = 0;
    while (f > 0){
      sum = (sum + bit[f])%mod;
      f -= f&(-f);
    }
    return sum;
  }
};

int main(){
    ll n;
    cin >> n;
    
    ll a[n];
    vector <ll> all;
    for (ll i = 0; i < n; ++i){
      cin >> a[i];
      all.push_back(a[i]);
    }
    
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    
    for (ll i = 0; i < n; ++i) a[i] = lower_bound(all.begin(), all.end(), a[i]) - all.begin() + 1;
    
    ll sum = 0;
    fen fwtOdd(n), fwtEven(n);
    
    for (ll i = 0; i < n; ++i){
      ll cur = a[i];
      //cout << "Current value: " << cur << "\n";
      ll dp;
      if (all[cur-1]%2 == 0){
        dp = (fwtOdd.qry(cur-1) + 1)%mod;
        fwtEven.upd(cur, dp);
      }
      else{
        dp = (fwtEven.qry(cur-1) + 1)%mod;
        fwtOdd.upd(cur, dp);
      }
      //cout << "Number of ss ending here: " << dp << "\n";
      sum = (sum + dp)%mod;
    }
    
    cout << sum << "\n";
}