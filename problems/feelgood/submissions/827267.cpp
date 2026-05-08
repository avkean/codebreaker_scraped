#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

const ll MOD = 1e9+7;

struct Node {
  ll ways;
  array<ll, 10> cnt;
  Node() {
    ways = 0;
    cnt.fill(0);
  }
};

string digits;
int L;
Node memo[20][2];
bool seen[20][2];

Node dfs(int pos, bool tight, bool leading) {
  if (pos == L) {
    Node base;
    base.ways = 1;
    return base;
  }
  if (!tight && seen[pos][leading]) return memo[pos][leading];
  int limit = tight ? (digits[pos] - '0') : 9;
  Node res;
  for (int d = 0; d <= limit; ++d) {
    bool ntight = tight && (d == limit);
    bool nleading = leading && (d == 0);
    Node child = dfs(pos+1, ntight, nleading);
    res.ways = (res.ways + child.ways) % MOD;
    for (int k = 0; k < 10; ++k) res.cnt[k] = (res.cnt[k] + child.cnt[k]) % MOD;
    if (!(leading && d == 0)) res.cnt[d] = (res.cnt[d] + child.ways) % MOD;
  }
  if (!tight) {
    seen[pos][leading] = 1;
    memo[pos][leading] = res;
  }
  return res;
}

array<ll, 10> count_up_to(uint64_t N) {
  if (N == (uint64_t)(-1)) {
    array<ll, 10> z;
    z.fill(0);
    return z;
  }
  digits = to_string(N);
  L = (int)digits.size();
  for (int i = 0; i < 20; ++i) for (int j = 0; j < 2; ++j) seen[i][j] = 0;
  Node ans = dfs(0, 1, 1);
  return ans.cnt;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  uint64_t A, B;
  cin >> A >> B;
  auto cntB = count_up_to(B);
  auto cntA1 = (A == 0) ? array<ll, 10>{} : count_up_to(A-1);
  for (int d = 0; d < 10; ++d) {
    ll x = cntB[d] - cntA1[d];
    x %= MOD;
    if (x < 0) x += MOD;
    cout << x << '\n';
  }
}