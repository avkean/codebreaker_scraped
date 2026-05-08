#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n, m;
    cin >> n >> m;
    
    //mth largest - at least m values >= to it
    //no more than/equal >= m
    
    ll a[n], b[n];
    ll wocao = 0;
    for (ll i = 0; i < n; ++i){
      cin >> a[i] >> b[i];
      wocao = max(wocao, max(a[i], b[i]));
    }
    
    auto feasible = [&](ll x){
      ll init = 0;
      for (ll i = 0; i < n; ++i){
        if (a[i] >= x) init++;
      }
      
      ll d[n];
      for (ll i = 0; i < n; ++i){
        //no of cards >= x u wld gain if u flip
        ll atFirst = (a[i] >= x);
        ll end = (b[i] >= x);
        d[i] = end - atFirst;
      }
      
      //maximise no >= x
      ll kadanes[n];
      ll rm = 0;
      for (ll i = 0; i < n; ++i){
        kadanes[i] = max((i > 0 ? kadanes[i-1] + d[i] : d[i]), d[i]);
        rm = max(rm, kadanes[i]);
      }
      
      init += rm;
      
      if (init >= m) return true;
      return false;
    };
    
    ll low = 0, high = wocao, mid, ans = -1;
    while (low <= high){
      mid = (low+high)/2;
      if (feasible(mid)){
        ans = mid;
        low = mid+1;
      }
      else high = mid-1;
    }
    
    cout << ans << "\n";
}