#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n;
    cin >> n;
    
    ll pe[n];
    ll rm = 0;
    for (ll i = 0; i < n; ++i){
      cin >> pe[i];
      rm = max(rm, pe[i]);
    }
    
    auto feasible = [&](ll x){
      vector<ll> p(pe, pe + n);

      for (ll i = n-1; i >= 2; --i){
        if (p[i] < x) return false;
        ll d = min(pe[i] / 3, (p[i] - x) / 3);
        p[i-1] += d;
        p[i-2] += 2*d;
      }

      return (p[0] >= x && p[1] >= x);
    };
    
    ll low = 0, high = rm, mid, ans;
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