#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
    ll n, k;
    cin >> n >> k;
    
    ll a[n+1], p[n+1]; p[0] = 0;
    for (ll i = 1; i <= n; ++i){
      cin >> a[i];
      p[i] = p[i-1] + a[i];
    }
    
    //max(p[r] - p[l]) such that r-l <= k -> r <= k+l -> r-k <= l -> l >= r-k
    //minimum p[l]
    deque <ll> dp;
    dp.push_back(0);
    ll ans = 0;
    for (ll r = 1; r <= n; ++r){
      while (!dp.empty() && dp.front() < r-k) dp.pop_front();
      ans = max(ans, p[r] - p[dp.front()]); //min element at the front
      while (!dp.empty() && p[dp.back()] >= p[r]) dp.pop_back();
      dp.push_back(r);
    }
    cout << ans << "\n";
}