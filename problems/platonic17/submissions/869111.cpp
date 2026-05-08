#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() 
{
  ll n; cin >> n;
  vector<ll> bulb(n), suffix(n,0), prefix(n,0), pre2(n,0);
  for (ll i = 0 ; i < n; i++){cin >> bulb[i];}
  
  suffix[n-1] = bulb[n-1];
  for (ll i = n-2; i >= 0; i--){
    suffix[i] = suffix[i+1] + bulb[i];
  }
  
  prefix[0] = (!bulb[0]);
  for (ll i = 1; i < n; i++){
    prefix[i] = prefix[i-1] + (!bulb[i]);
  }
  
  
  
  ll ans = min(prefix[n-1], suffix[0]);
  for (ll i = 0 ; i < n-1 ; i++){
    ans = min(prefix[i] + suffix[i+1], ans);
  }
  cout << ans;
}