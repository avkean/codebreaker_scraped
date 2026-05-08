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

struct Envelope {
  int w, h;
};

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, w, h;
  cin >> n >> w >> h;
  vc<Envelope> envelopes;
  rep(i, 0, n) {
    int wi, hi;
    cin >> wi >> hi;
    if (wi > w && hi > h) envelopes.pb({wi, hi});
  }
  if (!sz(envelopes)) {
    cout << 0;
    return 0;
  }
  sort(all(envelopes), [](const Envelope &a, const Envelope &b) {
    if (a.w != b.w) return a.w < b.w;
    return a.h > b.h;
  });
  vc<int> dp;
  for (auto &env : envelopes) {
    auto it = lower_bound(all(dp), env.h);
    if (it == dp.end()) dp.pb(env.h);
    else *it = env.h;
  }
  cout << sz(dp);
}