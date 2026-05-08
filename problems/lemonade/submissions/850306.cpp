#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
using namespace std;
typedef long long ll;
typedef double dbl;
typedef pair<ll,ll> pii;
 
const int maxn = 1e2+5,maxv = 1e5+5,MOD = 1e9+7;
ll N,W,ans,dp[2][maxv];//dp[i][j] = min weight untuk dapat value j ketika mengkonsider i index pertama
pii A[maxn];
 
int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  cin >> N >> W;
  for(int i =1; i <= N; i++){
    cin >> A[i].fi >> A[i].se;
  }
  memset(dp,-1,sizeof dp);
  dp[0][0] = 0;
  for(int i =1; i <= N; i++){
    for(ll j =1; j <= 1e5; j++){
      ll a = dp[0][j];
      ll b = -1;
      if(j-A[i].se >= 0)b = dp[0][j-A[i].se];
      if(a != -1 && b != -1) dp[1][j] = min(a,b+A[i].fi);
      else if(b!= -1) dp[1][j] = b+A[i].fi;
      else if(a != -1) dp[1][j]= a;
      if(dp[1][j] != -1 && dp[1][j] <= W){
        //cout << j << " ";
        ans = max(ans,j);
      }
    }
    for(ll j =1; j <= 1e5; j++){
      dp[0][j] = dp[1][j];
      dp[1][j] = -1;
    }
  }
  cout << ans << endl;
}