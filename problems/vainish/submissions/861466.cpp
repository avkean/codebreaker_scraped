#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n;
    cin >> n;
    
    ll a[n+1];
    ll rm = 0;
    for (ll i = 1; i <= n; ++i){
      cin >> a[i];
      rm = max(rm, a[i]);
    }
    
    ll cnt[rm+1];
    memset(cnt, 0, sizeof(cnt));
    for (ll i = 1; i <= n; ++i) cnt[a[i]]++;
    
    ll dp[n+1]; //dp[i]: maximum value picked from numbers with value <= i
    dp[0] = 0;
    
    for (ll i = 1; i <= rm; ++i){
      //either pick or dont pick
      dp[i] = max(((i >= 2 ? dp[i-2] : 0) + cnt[i]*i), dp[i-1]);
    }
    
    cout << dp[rm] << "\n";
}