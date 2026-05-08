#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  vector<ll> a;
  a.push_back(0);
  ll x;
  cin >> x;
  a.push_back(x);
  for (int i = 2; i <= n; ++i) {
    char op; ll v;
    cin >> op >> v;
    if (op == '-') a.push_back(-v);
    else if (a.back() > 0) a.back() += v;
    else a.push_back(v);
  }
  int msz = (int)a.size();
  vector<ll> ps(msz, 0);
  for (int i = 1; i < msz; ++i) ps[i] = ps[i-1] + a[i];
  ll ans = ps[msz-1];
  ll sum = 0;
  for (int i = msz - 2; i >= 1; --i) {
    sum += llabs(a[i+1]);
    if (a[i] < 0) ans = max(ans, ps[i-1] + a[i] - a[i+1] + (sum - llabs(a[i+1])) );
  }
  cout << ans << '\n';
  return 0;
}