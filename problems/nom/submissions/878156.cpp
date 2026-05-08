//nCk ways to choose which numbers violate the rule
//f(k) ways to pick the violating position pairs
//k! ways to match the k chosen numbers to the k chosen position pairs
//2^k ways to arrange the green/grey stones within each of the k position pairs
//(2n-2k)! ways to arrange the remaining stones
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll MOD = 1e9+7;
const int MAX = 4005;

ll fact[MAX], invfact[MAX], inv[MAX], inv2pow[MAX];

ll power(ll base, ll exp) {
  ll res=  1;
  base %= MOD;
  while (exp) {
    if (exp&1) res = (res*base)%MOD;
    base = (base*base)%MOD;
    exp >>= 1;
  }
  return res;
}

ll nCr(int n, int r) {
  if (r < 0 || r > n) return 0;
  return fact[n]*invfact[r]%MOD*invfact[n-r]%MOD;
}

ll ways(int S, int j) {
  if (2*j > S) return 0;
  ll res = fact[S];
  res = res*invfact[j]%MOD;
  res = res*invfact[S-2*j]%MOD;
  res = res*inv2pow[j]%MOD;
  return res;
}

vector<ll> multiply(const vector<ll> &A, const vector<ll> &B) {
  if (A.empty() || B.empty()) return {};
  vector<ll> C(A.size()+B.size()-1, 0);
  for (int i = 0 ; i < A.size(); ++i) if (A[i]) for (int j = 0; j < B.size(); ++j) C[i+j] = (C[i+j]+A[i]*B[j])%MOD;
  return C;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int n, m;
  cin >> n >> m;
  fact[0] = fact[1] = invfact[0] = invfact[1] = inv[1] = inv2pow[0] = 1;
  for (int i = 2; i < MAX; ++i) {
    fact[i] = fact[i-1]*i%MOD;
    inv[i] = MOD-MOD/i*inv[MOD%i]%MOD;
    invfact[i] = invfact[i-1]*inv[i]%MOD;
  }
  for (int i = 1; i < MAX; ++i) inv2pow[i] = inv2pow[i-1]*inv[2]%MOD;
  int q = (2*n)/m, r = (2*n)%m;
  vector<ll> polya, polyb;
  for (int i = 0; i <= (q+1)/2; ++i) polya.push_back(ways(q+1, i));
  for (int i = 0; i <= q/2; ++i) polyb.push_back(ways(q, i));
  vector<ll> ans = {1};
  for (int i = 0; i < r; ++i) ans = multiply(ans, polya);
  for (int i = 0; i < m-r; ++i) ans = multiply(ans, polyb);
  ll final_ans = 0;
  for (int i = 0; i <= n; ++i) {
    if (i >= ans.size()) break;
    ll term = nCr(n, i);
    term = term*fact[i]%MOD;
    term = term*power(2, i)%MOD;
    term = term*ans[i]%MOD;
    term = term*fact[2*n-2*i]%MOD;
    if (i&1) final_ans = (final_ans-term+MOD)%MOD;
    else final_ans = (final_ans+term)%MOD;
  }
  cout << final_ans;
}