#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf=1e18;

int main() {
  ios_base::sync_with_stdio(false); cin.tie(0);  cout.tie(0);

  int n,m;
  cin>>n>>m;
  vector<ll> dp(m+1, -inf);
  dp[0]=0;

  for (int i=0; i<n; i++) {
    ll x;
    cin>>x;
    for (int j=min(i,m-1); j>=0; j--) {
      dp[j+1]=max(dp[j+1], 1ll*(j+1)*x+dp[j]);
    }
  }

  cout<<dp[m];

  return 0;
}
