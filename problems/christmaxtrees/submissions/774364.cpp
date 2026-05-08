#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define ii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vc<int> trees(n);
  set<int> occupied;
  queue<ii> q;
  rep(i, 0, n) {
    cin >> trees[i];
    occupied.insert(trees[i]);
    q.push({trees[i], 0});
  }
  vc<int> people;
  int tot_dist = 0;
  while (sz(q) && sz(people) < m) {
    auto [pos, dist] = q.front();
    q.pop();
    for (int np : {pos-1, pos+1}) {
      if (occupied.count(np) == 0) {
        occupied.insert(np);
        people.pb(np);
        tot_dist += dist+1;
        q.push({np, dist+1});
        if (sz(people) == m) break;
      }
    }
  }
  cout << tot_dist << '\n';
  rep(i, 0, sz(people)) cout << people[i] << ' ';
}