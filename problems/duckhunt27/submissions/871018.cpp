#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n, m;
    cin >> n >> m;
    
    ll a[n+5]; memset(a, 0, sizeof(a));
    
    while (m--){
      ll l, r;
      cin >> l >> r;
      a[l]++; a[r+1]--;
    }
    
    ll p[n+1]; p[0] = 0;
    ll ans = LLONG_MAX;
    for (ll i = 1; i <= n; ++i){
      p[i] = p[i-1] + a[i];
      ans = min(ans, p[i]);
    }
    cout << ans << "\n";
}