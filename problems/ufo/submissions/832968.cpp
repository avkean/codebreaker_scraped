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

struct Interval {
  ll start, end, profit;
};

bool cmp1(const Interval &a, const Interval &b) {
  if (a.start == b.start) return a.end < b.end;
  return a.start < b.start;
}

bool cmp2(const Interval &a, const Interval &b) {
  if (a.start == b.start) return a.end > b.end;
  return a.start < b.start;
}

ll wlis(const vector<pair<ll, ll>> &vec) {
  int n = vec.size();
  vector<ll> dp(n);
  ll ans = 0;
  for (int i = 0; i < n; ++i) {
    dp[i] = vec[i].sc;
    for (int j = 0; j < i; ++j) if (vec[j].fr <= vec[i].fr) mxto(dp[i], dp[j] + vec[i].sc);
    mxto(ans, dp[i]);
  }
  return ans;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  ll f;
  cin >> n >> f;
  vector<Interval> intervals;
  vector<ll> coords;
  for (int i = 0; i < n; ++i) {
    ll s, e, p;
    cin >> s >> e >> p;
    intervals.pb({s, e, p});
    coords.pb(s);
    coords.pb(e);
  }
  intervals.pb({0, f+1, 0});
  coords.pb(0);
  coords.pb(f+1);
  sort(coords.begin(), coords.end());
  coords.erase(unique(coords.begin(), coords.end()), coords.end());
  for (auto &it : intervals) {
    it.start = lower_bound(coords.begin(), coords.end(), it.start) - coords.begin();
    it.end = lower_bound(coords.begin(), coords.end(), it.end) - coords.begin();
  }
  vector<Interval> temp = intervals;
  sort(temp.begin(), temp.end(), cmp1);
  vector<pair<ll, ll>> qv;
  for (auto &it : temp) qv.pb({it.end, it.profit});
  ll fa = wlis(qv);
  sort(intervals.begin(), intervals.end(), cmp2);
  int m = intervals.size();
  vector<ll> dp(m);
  ll sa = 0;
  for (int i = m-1; i >= 0; --i) {
    dp[i] = intervals[i].profit;
    map<ll, ll> best;
    ll cur = 0;
    for (int j = m-1; j > i; --j) if (intervals[j].end <= intervals[i].end) {
      auto it = best.lower_bound(intervals[j].end);
      if (it == best.end()) mxto(cur, dp[j]);
      else mxto(cur, dp[j] + it->sc);
      best[intervals[j].start] = cur;
      mxto(dp[i], intervals[i].profit + cur);
    }
    mxto(sa, dp[i]);
  }
  cout << fa << ' ' << sa;
}