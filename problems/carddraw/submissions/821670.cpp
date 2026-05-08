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

struct Node {
  bool is_small;
  int val;
  Node(bool s = 0, int v = 0): is_small(s), val(v) {}
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int tc;
  cin >> tc;
  ll total_answer = 0;
  while (tc--) {
    int p, n;
    cin >> p >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    if (n == 0) continue;
    if (p == 1) {
      priority_queue<int> pq;
      pq.push(a[0]);
      int idx = 1;
      ll turns = 0;
      while (idx < n) {
        int x = pq.top();
        ++turns;
        int take = x;
        while (take-- > 0 && idx < n) pq.push(a[idx++]);
      }
      total_answer += turns;
    } else {
      deque<Node> deck;
      for (int i = 1; i < n; ++i) {
        if (a[i] == 1) {
          if (!deck.empty() && deck.back().is_small) deck.back().val++;
          else deck.pb({1, 1});
        } else deck.pb({0, a[i]});
      }
      priority_queue<int> pq;
      pq.push(a[0]);
      ll turns = 0;
      auto append_ones = [&](int k) {
        if (k <= 0) return;
        if (!deck.empty() && deck.back().is_small) deck.back().val += k;
        else deck.pb({1, k});
      };
      auto append_big = [&](int v) {
        deck.pb({0, v});
      };
      while (!deck.empty()) {
        int mx = pq.top();
        if (mx > 1) {
          pq.pop();
          ++turns;
          append_big(mx);
          int need = mx;
          while (need > 0 && !deck.empty()) {
            if (deck.front().is_small) {
              int take = min(need, deck.front().val);
              for (int t = 0; t < take; ++t) pq.push(1);
              deck.front().val -= take;
              need -= take;
              if (deck.front().val == 0) deck.ppf();
            } else {
              pq.push(deck.front().val);
              deck.ppf();
              --need;
            }
          }
        } else {
          if (deck.front().is_small) {
            int c = deck.front().val;
            pq.pop();
            deck.ppf();
            if (deck.empty()) {
              append_ones(c+1);
              turns += (ll)(c+1);
              break;
            } else {
              int bigv = deck.front().val;
              deck.ppf();
              pq.push(bigv);
              append_ones(c+1);
              turns += (ll)(c+1);
            }
          } else {
            pq.pop();
            int bigv = deck.front().val;
            deck.ppf();
            pq.push(bigv);
            append_ones(1);
            ++turns;
          }
        }
      }
      total_answer += turns;
    }
  }
  cout << total_answer;
}