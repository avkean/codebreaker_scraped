#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main() 
{
    ll n, c;
    cin >> n >> c;
    
    ll x[n], s[n];
    for (ll i = 0; i < n; ++i) cin >> x[i];
    for (ll i = 0; i < n; ++i) cin >> s[i];
    
    auto can = [&x, &s, c, n](ll t){
      //get indices of ppl taking trippi troppi
      vector <ll> indices;
      for (ll i = 0; i < n; ++i){
        if (x[i]*s[i] > t){
          indices.push_back(i);
        }
      }
      
      if (indices.empty()) return true; //everyone walks
      
      ll num = indices.size();
      if (c * num > t) return false; // teleport itself exceeds limit
      
      ll lb = -1e18, ub = 1e18;
      for (ll i : indices){
		    ll withoutTime = t - c*num;
        ll consL = withoutTime/s[i];
		    ll consU = (withoutTime+s[i]-1)/s[i];
        if (consL < 0 || consU < 0) return false; //min will be more than max
        ll minP = x[i] - consL, maxP = x[i] + consL;
        lb = max(lb, minP);
        ub = min(ub, maxP);
      }
      if (lb > ub) return false;
      return true;
    };
    
    ll maxT = 0;
    for (ll i = 0; i < n; ++i) maxT = max(maxT, x[i]*s[i]);
    
    ll low = 0, high = maxT, mid, ans;
    while (low <= high){
      mid = (low+high)/2;
      if (can(mid)){
        ans = mid;
        high = mid-1;
      }
      else{
        low = mid+1;
      }
    }
    cout << ans << "\n";
}