#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll MOD = 1e9+7;

ll power(ll base, ll exp) {
  ll res = 1;
  base %= MOD;
  while (exp) {
    if (exp&1) res = (res*base)%MOD;
    base = (base*base)%MOD;
    exp >>= 1;
  }
  return res;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int n;
  ll k;
  cin >> n >> k;
  vector<int> f(n+1);
  for (int i = 1; i <= n; ++i) cin >> f[i];
  vector<int> state(n+1, 0);
  ll tw = 1;
  int cnc = 0;
  for (int i = 1; i <= n; ++i) if (state[i] == 0) {
    int curr = i;
    vector<int> path;
    while (state[curr] == 0) {
      state[curr] = 1;
      path.push_back(curr);
      curr = f[curr];
    }
    if (state[curr] == 1) {
      int L = 1, temp = f[curr];
      while (temp != curr) {
        L++;
        temp = f[temp];
      }
      cnc += L;
      if (L == 1) tw = (tw*k)%MOD;
      else {
        ll km1 = (k-1)%MOD, t1 = power(km1, L), t2 = km1;
        if (L&1) t2 = -t2;
        ll cw = (t1+t2)%MOD;
        cw = (cw+MOD)%MOD;
        tw = (tw*cw)%MOD;
      }
    }
    for (int node : path) state[node] = 2;
  }
  ll trw = power((k-1+MOD)%MOD, n-cnc);
  tw = (tw*trw)%MOD;
  cout << tw;
}