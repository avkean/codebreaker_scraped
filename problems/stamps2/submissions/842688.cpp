#include <bits/stdc++.h>
using namespace std;
#define int long long

int n, m, ans = 0;
vector<int> a;

/*
   1 2 3 4 1 2 3 4 -> N -> (a, ?)
   2 3 4 1 2 3 4 1 -> N -> (?, b)
   N - N
   1 2 3 1 3 4 4 2 -> 4 -> (?, b) -> (1, 1) (2, 1) (3, 1)
   2 3 1 3 4 4 2 1  -> 3 -> (a, ?) -> (1, 1) (1, 3) (1, 4)
   - dist + N
   
   
   
   N - dist
   4 - 3
 */
signed main()
{
  int N, X, Q, K;
  cin >> N >> X;
  vector<int> A(2 * N), C(2 * N);
  vector<pair<int, int>> pos(N + 1, {-1, -1});
  int invs = 0, r_cnt = 0;
  for (int i = 0; i < 2 * N; i++)
  {
    cin >> A[i];
    if (pos[A[i]].first == -1)
    {
      invs += r_cnt;
      pos[A[i]].first = i;
    }
    else 
    {
      r_cnt++;
      pos[A[i]].second = i;
    }
  }
  for (int i = 0; i < 2 * N; i++)
  {
    cin >> C[i];
  }
  vector<int> valid(2 * N);
  valid[0] = N * N - invs;
  for (int i = 1; i < 2 * N; i++)
  {
    // 1 2 1 3 2 3 -> 2
    // 1 3 2 3 1 2
    int dist = pos[A[i - 1]].second - pos[A[i - 1]].first;
    if (i - 1 == pos[A[i - 1]].second)
      dist = 2 * N - dist;
    valid[i] = valid[i - 1] + N - dist;
  }
  vector<array<int, 3>> vals(2 * N);
  for (int i = 0; i < 2 * N; i++)
  {
    vals[i] = {valid[i], C[i], C[i] - valid[i] * X};
  }
  sort(vals.begin(),vals.end());
  vector<int> sufC(2 * N), pref(2 * N);
  for(int i = 2 * N - 1; i >= 0; i--)
  {
    int nxtC = 2e18;
    if (i != 2 * N - 1)
      nxtC = sufC[i+1];
    sufC[i] = min(nxtC, vals[i][1]);
  }
  for (int i = 0; i < 2 * N; i++)
  {
    int pre = 2e18;
    if (i > 0)
      pre = pref[i-1];
    pref[i] = min(pre, vals[i][2]);
  }
  cin >> Q;
  for (int i = 0; i < Q; i++)
  {
    cin >> K;
    int idx = lower_bound(vals.begin(),vals.end(),array<int, 3> {K,0,0}) - vals.begin();
    int min_cost = 2e18;
    if (idx < 2 * N)
      min_cost = min(min_cost, sufC[idx]);
    if (idx > 0)
      min_cost = min(min_cost, pref[idx - 1] + K * X);
    
   
    cout << min_cost << endl;
  }
}













