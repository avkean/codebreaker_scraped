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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  vector<ll> xs(N), ys(N);
  unordered_set<ull> catPos;
  catPos.reserve(N*2);
  for (int i = 0; i < N; ++i) {
    ll x, y;
    cin >> x >> y;
    xs[i] = x;
    ys[i] = y;
    ull key = ((ull)x<<32) | (ull)y;
    catPos.insert(key);
  }
  sort(xs.begin(), xs.end());
  sort(ys.begin(), ys.end());
  vector<ll> px(N), py(N);
  for (int i = 0; i < N; ++i) {
    px[i] = xs[i] + (i ? px[i-1] : 0);
    py[i] = ys[i] + (i ? py[i-1] : 0);
  }
  ll totalX = px.empty() ? 0 : px.back();
  ll totalY = py.empty() ? 0 : py.back();
  int M;
  cin >> M;
  while (M--) {
    ll qx, qy;
    cin >> qx >> qy;
    ull qkey = ((ull)qx<<32) | (ull)qy;
    if (catPos.find(qkey) != catPos.end()) {
      cout << "Cannot build here.\n";
      continue;
    }
    int kx = upper_bound(xs.begin(), xs.end(), qx) - xs.begin();
    ll sumLeftX = (kx == 0 ? 0 : px[kx-1]);
    ll distX = qx * (ll)kx - sumLeftX;
    ll sumRightX = totalX - sumLeftX;
    distX += (sumRightX - qx * (ll)(N-kx));
    int ky = upper_bound(ys.begin(), ys.end(), qy) - ys.begin();
    ll sumLeftY = (ky == 0 ? 0 : py[ky-1]);
    ll distY = qy * (ll)ky - sumLeftY;
    ll sumRightY = totalY - sumLeftY;
    distY += (sumRightY - qy * (ll)(N-ky));
    cout << (distX + distY) << '\n';
  }
}