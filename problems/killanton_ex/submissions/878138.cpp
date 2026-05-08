#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MAX_MASK = 1<<26;

ll dp[MAX_MASK];
int8_t parent[MAX_MASK];
ll sum1[26][8192], sum2[26][8192];

void solve() {
  string a;
  cin >> a;
  bool present[256] = {0};
  for (char c : a) present[(unsigned char)c] = 1;
  int k = 0, char_to_id[256];
  char id_to_char[26];
  for (int i = 0; i < 256; ++i) if (present[i]) {
    if (k >= 26) break;
    char_to_id[i] = k;
    id_to_char[k] = i;
    k++;
  }
  vector<ll> count(k, 0);
  vector<vector<ll>> inv_cnt(k, vector<ll>(k, 0));
  for (char c : a) {
    int id = char_to_id[(unsigned char)c];
    for (int i = 0; i < k; ++i) inv_cnt[id][i] += count[i];
    count[id]++;
  }
  int k1 = min(13, k), k2 = k-k1;
  for (int i = 0; i < k; ++i) {
    for (int mask = 0; mask < (1<<k1); ++mask) {
      ll s = 0;
      for (int bit = 0; bit < k1; ++bit) if ((mask>>bit)&1) s += inv_cnt[bit][i];
      sum1[i][mask] = s;
    }
    for (int mask = 0; mask < (1<<k2); ++mask) {
      ll s = 0;
      for (int bit = 0; bit < k2; ++bit) if ((mask>>bit)&1) s += inv_cnt[k1+bit][i];
      sum2[i][mask] = s;
    }
  }
  dp[0] = 0;
  int max_mask = 1<<k;
  for (int mask = 1; mask < max_mask; ++mask) {
    ll bv = -1;
    int bl = -1, tm = mask;
    while (tm > 0) {
      int i = __builtin_ctz(tm);
      tm &= tm-1;
      int pm = mask^(1<<i);
      int p1 = pm&((1<<k1)-1), p2 = pm>>k1;
      ll cand = dp[pm]+sum1[i][p1]+sum2[i][p2];
      if (cand > bv) {
        bv = cand;
        bl = i;
      }
    }
    dp[mask] = bv;
    parent[mask] = bl;
  }
  int cm = max_mask-1;
  vector<int> order;
  order.reserve(k);
  while (cm > 0) {
    int lc = parent[cm];
    order.push_back(lc);
    cm ^= (1<<lc);
  }
  reverse(order.begin(), order.end());
  string b = "";
  b.reserve(a.size());
  for (int idx : order) b.append(count[idx], id_to_char[idx]);
  cout << b << '\n';
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  solve();
}