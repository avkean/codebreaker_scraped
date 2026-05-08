#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll l, n;
  cin >> l >> n;
  
  vector < pair <ll, ll> > r(n);
  for (ll i = 0; i < n; ++i){
    ll start, range;
    cin >> start >> range;
    r[i].first = max(start-range, 0LL); r[i].second = min(start+range, l);
  }
  
  sort(r.begin(), r.end());
  
  ll maxEnd[n];
  ll cur = -67;
  for (ll i = 0; i < n; ++i){
    cur = max(cur, r[i].second);
    maxEnd[i] = cur;
  }
  
  ll curEnd = 0;
  ll ans = 0;
  while (curEnd < l){
    //among routers with range starting at <= curEnd, find maximum reachable end point
    ll idx = upper_bound(r.begin(), r.end(), make_pair(curEnd, LLONG_MAX)) - r.begin();
    idx--;
    if (idx < 0){
      cout << -1 << "\n";
      return 0;
    }
    //choose one with max endpoint
    ll toReach = maxEnd[idx];
    if (toReach <= curEnd){
      cout << -1 << "\n";
      return 0;
    }
    ans++;
    curEnd = toReach;
  }
  cout << ans << "\n";
}