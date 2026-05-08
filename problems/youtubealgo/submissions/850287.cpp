#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
using namespace std;
typedef long long ll;
typedef double dbl;
typedef pair<ll,ll> pii;

 
const int maxn = 2e3+5,MOD = 1e9+7;
ll N,K,X,A[maxn],dp[maxn];//dp is prefmax

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  cin >> N >> K >> X;
  for(int i =1; i <= N; i++){
    cin >> A[i];
    if(i < X )continue;
    priority_queue<int,vector<int>, greater<int>> pq;
    pq.push(A[i]);
    for(int j = i-1; j > 0; j--){
      pq.push(A[j]);
      if(i - j + 1< max(X,K))continue;
      while(pq.size() > X) pq.pop();
      auto cur = pq.top();
      dp[i] = max(dp[i],dp[j-1] + cur);
    }
    dp[i] = max(dp[i],dp[i-1]);
  }
  cout << dp[N] << endl;
}