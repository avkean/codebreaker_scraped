#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll win(ll a, ll b){
  //if a will win b
  //0 - rock, 1 - paper, 2 - scissors
  if (a == 1 && b == 0) return 1;
  if (a == 2 && b == 1) return 1;
  if (a == 0 && b == 2) return 1;
  return 0;
}
int main(){
  ll n, k;
  cin >> n >> k;
  ll fj[n+1];
  for (ll i = 1; i <= n; ++i){
    char mv;
    cin >> mv;
    if (mv == 'H') fj[i] = 0;
    if (mv == 'P') fj[i] = 1;
    if (mv == 'S') fj[i] = 2;
  }
  ll dp[n+1][k+1][3]; //dp[i][j][k]: max no of rounds among first i if u switch j times and current is k
  for (ll i = 0; i <= n; ++i){
    for (ll j = 0; j <= k; ++j){
      for (ll cur = 0; cur < 3; ++cur) dp[i][j][cur] = -10000000000;
    }
  }
  for (ll j = 0; j <= k; ++j){
    for (ll m = 0; m < 3; ++m) dp[0][j][m] = 0;
  }
  for (ll i = 1; i <= n; ++i){
    for (ll j = 0; j <= k; ++j){
      for (ll m = 0; m < 3; ++m){
        dp[i][j][m] = dp[i-1][j][m] + win(m, fj[i]);
        if (j > 0){
          for (ll alt = 0; alt < 3; ++alt){
            if (alt == m) continue;
            dp[i][j][m] = max(dp[i][j][m], dp[i-1][j-1][alt] + win(m, fj[i]));
          }
        }
      }
    }
  }
  ll best = -67;
  for (ll i = 0; i <= k; ++i){
    for (ll mv = 0; mv < 3; ++mv){
      best = max(best, dp[n][i][mv]);
    }
  }
  cout << best << "\n";
}