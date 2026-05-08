#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef unsigned long long ull;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

int sumdigitsint(int x) {
  int s = 0;
  while (x) {
    s += x % 10;
    x /= 10;
  }
  return s;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  ull n;
  int k;
  cin >> n >> k;
  string s = to_string(n);
  int L = s.size();
  vector<int> nd(L);
  for (int i = 0; i < L; ++i) nd[i] = s[L-1-i] - '0';
  const int maxcarry = 1000;
  const int offset = 9*L;
  const int D = 2*offset + 1;
  vector<vector<ll>> sufdp(L+1);
  sufdp[0].assign((maxcarry+1) * D, 0);
  sufdp[0][offset] = 1;
  for (int len = 1; len <= L; ++len) {
    vector<ll> &prev = sufdp[len-1];
    vector<ll> cur((maxcarry+1) * D, 0);
    for (int c = 0; c <= maxcarry; ++c) {
      int baseidx = c * D;
      for (int di = 0; di < D; ++di) {
        ll cnt = prev[baseidx + di];
        if (!cnt) continue;
        int diff = di - offset;
        for (int d = 0; d <= 9; ++d) {
          int val = k * d + c;
          int outd = val % 10;
          int c2 = val / 10;
          if (c2 > maxcarry) continue;
          int newdiff = diff + d - outd;
          int newidx = newdiff + offset;
          if (newidx < 0 || newidx >= D) continue;
          cur[c2*D + newidx] += cnt;
        }
      }
    }
    sufdp[len].swap(cur);
  }
  ll answer = 0;
  for (int len = 1; len <= L-1; ++len) {
    int suflen = len - 1;
    vector<ll> &dpsuf = sufdp[suflen];
    for (int msd = 1; msd <= 9; ++msd) {
      for (int c_suf = 0; c_suf <= maxcarry; ++c_suf) {
        int baseidx = c_suf * D;
        for (int di = 0; di < D; ++di) {
          ll cntsuffix = dpsuf[baseidx + di];
          if (!cntsuffix) continue;
          int diff_suf = di - offset;
          int carry = c_suf;
          int val = k * msd + carry;
          int outd = val % 10;
          int carryfinal = val / 10;
          int pref_diff = msd - outd - sumdigitsint(carryfinal);
          if (diff_suf + pref_diff == 0) answer += cntsuffix;
        }
      }
    }
  }
  for (int pos = L-1; pos >= 0; --pos) {
    int limit = nd[pos];
    for (int dig = 0; dig < limit; ++dig) {
      if (pos == L-1 && dig == 0) continue;
      int suflen = pos;
      vector<ll> &dpsuf = sufdp[suflen];
      for (int c_suf = 0; c_suf <= maxcarry; ++c_suf) {
        int baseidx = c_suf * D;
        for (int di = 0; di < D; ++di) {
          ll cntsuffix = dpsuf[baseidx + di];
          if (!cntsuffix) continue;
          int diff_suf = di - offset;
          int carry = c_suf;
          int pref_diff = 0;
          for (int j = pos; j <= L-1; ++j) {
            int digitj = (j == pos ? dig : nd[j]);
            int val = k * digitj + carry;
            int outd = val % 10;
            carry = val / 10;
            pref_diff += digitj - outd;
          }
          pref_diff -= sumdigitsint(carry);
          if (diff_suf + pref_diff == 0) answer += cntsuffix;
        }
      }
    }
  }
  {
    int carry = 0, total_diff = 0;
    for (int j = 0; j <= L-1; ++j) {
      int digitj = nd[j];
      int val = k * digitj + carry;
      int outd = val % 10;
      carry = val / 10;
      total_diff += digitj - outd;
    }
    total_diff -= sumdigitsint(carry);
    if (total_diff == 0 && n >= 1) answer++;
  }
  cout << answer;
}