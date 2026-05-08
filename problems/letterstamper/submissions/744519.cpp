#include <bits/stdc++.h>
using namespace std;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define srtvc(a) sort(all(a))
#define bcsrtvc(a) sort(all(a), greater<__typeof__(a[0])>())
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define ef emplace_front
#define eb emplace_back
#define fr first
#define sc second
#define pq priority_queue
#define pii pair<int, int>
#define vc vector
#define dq deque
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

string S;
int dp[305][305][27];

int memo(int s, int e, int top) {
  if (s > e) return 0;
  if (dp[s][e][top] != -1) return dp[s][e][top];
  if (top == S[s]-'A'+1) dp[s][e][top] = memo(s+1, e, top);
  else {
    int mn = INT_MAX;
    rep(i, s, e+1) mnto(mn, memo(s, i, S[s]-'A'+1) + memo(i+1, e, top) + 1);
    dp[s][e][top] = mn;
  }
  return dp[s][e][top];
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> S;
  setval(dp, -1);
  cout << memo(0, sz(S)-1, 0)*2 + sz(S);
}