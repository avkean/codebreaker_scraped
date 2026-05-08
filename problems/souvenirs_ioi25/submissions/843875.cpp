#include <bits/stdc++.h>
#include "souvenirs_ioi25.h"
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

void buy_souvenirs(int N, ll P0) {
  vector<vector<int>> group(N);
  vector<ll> cost(N, 0);
  vector<int> cnt(N, 0);
  group[0] = {0};
  cost[0] = P0;
  stack<int> st;
  st.push(0);
  for (int cur = N-1; cur >= 1; --cur) {
    while (st.top() != cur) {
      int head = st.top();
      ll M;
      if (group[head].size() == 1) M = cost[head]-1;
      else M = cost[head] / (ll)group[head].size();
      auto res = transaction(M);
      vector<int> bought_list = res.fr;
      ll returned = res.sc, paid = M-returned;
      for (int t : bought_list) cnt[t]++;
      while (!bought_list.empty() && bought_list.back() > cur) {
        int idx = bought_list.back();
        paid -= cost[idx];
        bought_list.ppb();
      }
      if (bought_list.empty()) continue;
      int new_head = bought_list[0];
      group[new_head] = bought_list;
      cost[new_head] = paid;
      st.push(new_head);
    }
    st.pop();
    for (int i = 0; i < cur; ++i) if (!group[i].empty() && group[i].back() == cur) {
      group[i].ppb();
      cost[i] -= cost[cur];
    }
  }
  for (int i = 0; i < N; ++i) for (int need = cnt[i]; need < i; ++need) transaction(cost[i]);
}