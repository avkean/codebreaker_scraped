#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 998244353
int main(){
  ll n;
  cin >> n;
  
  pair <ll, ll> pt[n];
  for (ll i = 0; i < n; ++i) cin >> pt[i].first >> pt[i].second;
  
  ll cnt = 0;
  for (ll i = 0; i < n; ++i){
    for (ll j = i+1; j < n; ++j){
      ll yDiff = pt[j].second - pt[i].second;
      ll xDiff = pt[j].first - pt[i].first;
      //-1 <= yDiff/xDiff, yDiff/xDiff <= 1
      //-xDiff <= yDiff, yDiff <= xDiff
      //xDiff >= -yDiff, xDiff >= yDiff
      if (abs(yDiff) <= abs(xDiff)) cnt++;
    }
  }
  
  cout << cnt << "\n";
}