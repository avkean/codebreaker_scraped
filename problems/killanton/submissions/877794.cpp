#include <bits/stdc++.h>
using namespace std;

void solve() {
  string a;
  cin >> a;
  vector<long long> count(4, 0);
  vector<vector<long long>> inv(4, vector<long long>(4, 0));
  auto get_idx = [&](char c) {
    if (c == 'A') return 0;
    if (c == 'N') return 1;
    if (c == 'O') return 2;
    if (c == 'T') return 3;
    return -1;
  };
  for (char c : a) {
    int idx = get_idx(c);
    for (int i = 0; i < 4; ++i) inv[idx][i] += count[i];
    count[idx]++;
  }
  string p = "ANOT";
  string bp = p;
  long long max_inv = -1;
  sort(p.begin(), p.end());
  do {
    long long cur_inv = 0;
    for (int i = 0; i < 4; ++i) for (int j = i+1; j < 4; ++j) {
      int i1 = get_idx(p[i]), i2 = get_idx(p[j]);
      cur_inv += inv[i1][i2];
    }
    if (cur_inv > max_inv) {
      max_inv = cur_inv;
      bp = p;
    }
  } while (next_permutation(p.begin(), p.end()));
  string b = "";
  for (char c : bp) b += string(count[get_idx(c)], c);
  cout << b << '\n';
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int tc = 1;
  cin >> tc;
  while (tc--) solve();
}