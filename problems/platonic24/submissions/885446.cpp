#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pll pair<long, long>
#define endl "\n"
#define s second
#define f first
ll n, k;
vector<pll>event(n);

bool check(ll mid){
  // cout << mid << endl;
  // cout << endl;
  multiset<ll> s;
  ll cnt = 0;
  for (ll i = 0;  i < n ;i++){
    auto pos = s.lower_bound(event[i].first);
    if (pos != s.begin()){
      s.erase(prev(pos));
      s.insert(event[i].second);
      cnt++;
    }
    else if (s.size() < mid){
      s.insert(event[i].second);
      cnt++;
    }
    // for (auto x: s){cout << x << " ";}
    // cout << endl;
  }
  return cnt >= k;
}

int main() 
{
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cin >> n >> k;
  event.resize(n);
  for (ll i = 0 ; i < n; i++){
    cin >> event[i].f >> event[i].s;
  }
  ll low = 1, high = n, ans = n;
  sort(event.begin(), event.end(), [](auto &a, auto&b){
    if (a.second == b.second){return a.first < b.first;}
    return a.second < b.second;
  });
  while (low <= high){
    ll mid = low + (high - low)/2;
    if (check(mid)){
      ans = min(ans, mid);
      high = mid - 1;
    }
    else{
      low = mid + 1;
    }
  }
  cout << ans;
}