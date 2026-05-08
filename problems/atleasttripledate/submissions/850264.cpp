#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
using namespace std;
typedef long long ll;
typedef double dbl;
typedef pair<ll,ll> pii;

 
const int maxn = 2e3+5,MOD = 1e9+7;
ll N,dp[maxn];
bool vis[maxn];

ll solve(ll x){
  if(x == 0) return 1;
  if(x < 3) return 0;
  if(vis[x]) return dp[x];
  vis[x] = 1;
  for(int i = 3; i <= x; i++) dp[x] = (dp[x]+solve(x-i))%MOD;
  return dp[x];
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  cin >> N;
  cout << solve(N) << endl;
  
}