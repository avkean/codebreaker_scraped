#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, m, s;
  cin >> n >> m >> s;
  
  vector <ll> a(m), b(s);
  for (ll i = 0; i < m; ++i) cin >> a[i];
  for (ll i = 0; i < s; ++i) cin >> b[i];
  sort(b.begin(), b.end(), greater <ll>());
  sort(a.begin(), a.end());
  
  auto feasible = [&](ll x){
    //every cost <= x
    //check if count of possible meals >= n
    ll cnt = 0;
    ll idx = 0;
    for (ll i = 0; i < m; ++i){
      ll curA = a[i];
      ll maxB = x - a[i];
      while (idx < s && b[idx] > maxB) idx++;
      if (idx < s){
        cnt++;
        idx++;
      }
      if (cnt >= n) return true;
    }
    return false;
  };
  
  ll low = 0, high = 1e9, mid, ans;
  while (low <= high){
    mid = (low+high)/2;
    if (feasible(mid)){
      ans = mid;
      high = mid-1;
    }
    else low = mid+1;
  }
  cout << ans << "\n";
}