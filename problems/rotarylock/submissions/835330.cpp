#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct fen{
  vector <ll> bit;
  ll n;
  ll mod;
  
  fen(ll _n, ll _m){
    n = _n;
    mod = _m;
    bit.resize(n+1);
    fill(bit.begin(), bit.end(), 0);
  }
  
  void upd(ll f, ll v){
    while (f <= n){
      bit[f] = (bit[f] + v%mod)%mod;
      while (bit[f] < 0) bit[f] += mod;
      f += f&(-f);
    }
  }
  
  ll qry(ll f){
    ll sum = 0;
    while (f > 0){
      sum = (sum + bit[f]%mod)%mod;
      f -= f&(-f);
    }
    return sum;
  }
};

int main() 
{
    ll n, q, k;
    cin >> n >> q >> k;
    
    fen fwt(n, (1LL << k)); //difference array of rotations
    
    while (q--){
      ll op;
      cin >> op;
      if (op == 0){
        ll d, s;
        cin >> d >> s;
        
        fwt.upd(d, s);
      }
      if (op == 1){
        ll d;
        cin >> d;
        
        cout << fwt.qry(d) << "\n";
      }
    }
}