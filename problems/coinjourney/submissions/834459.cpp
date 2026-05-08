#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main() 
{
    ll n, q;
    cin >> n >> q;
    
    ll a[n+1];
    ll p[n+1]; p[0] = 0;
    for (ll i = 1; i <= n; ++i){
      cin >> a[i];
      p[i] = p[i-1] + a[i];
    }
    
    ll pMax[n+1];
    pMax[0] = 0;
    for (ll i = 1; i <= n; ++i) pMax[i] = max(pMax[i-1], p[i]);
    
    for (ll i = 0; i < q; ++i){
      ll c;
      cin >> c;
      
      ll idx = lower_bound(pMax+1, pMax+n+1, c) - pMax;
      if (idx == n+1) cout << -1 << " ";
      else cout << idx << " ";
    }
    
    cout << "\n";
}