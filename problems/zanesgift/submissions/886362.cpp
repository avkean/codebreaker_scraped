#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n;
  cin >> n;
  
  ll a[n];
  for (ll i = 0; i < n; ++i) cin >> a[i];
  
  ll dp[n+1]; dp[n] = 0; //dp[i]: max no of elements kept from i...n-1
  for (ll i = n-1; i >= 0; --i){
    dp[i] = dp[i+1];
    ll length = a[i]+1;
    if (i+length <= n){
      dp[i] = max(dp[i], dp[i+length] + length);
    }
  }
  
  cout << n - dp[0] << "\n";
}