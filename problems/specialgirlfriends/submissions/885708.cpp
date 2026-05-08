#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 1000000007

ll binexp(ll a, ll b){
  ll res = 1;
  ll curVal = a;
  while (b > 0){
    if (b&1) res = (res * (curVal%mod))%mod;
    curVal = (curVal*curVal)%mod;
    b >>= 1;
  }
  return res%mod;
}

int main(){
  ll n, t;
  cin >> n >> t;
  ll ans = 0;
  for (ll i = 0; i < n; ++i){
    ll x;
    cin >> x;
    ll local = binexp(x, t);
    ans = (ans + local)%mod;
  }
  cout << ans << "\n";
}