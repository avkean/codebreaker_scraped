#include "phimai.h"
#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int nx = 1e5 + 5;
ll pf[nx], dp[nx][2];

vector<long long> phimai(int N, int K, int Q, vector<long long> E, vector<int> L, vector<int> R) {
  for(int i = 0;i<N;i++) pf[i + 1] = pf[i] + E[i];
  vector<long long> ans(Q);
  deque<int> dq1, dq2;
  for(int i = 0;i<Q;i++){
    dp[R[i] + 1][0] = dp[R[i] + 1][1] = 0;
    dq1.push_front(R[i] + 1);
    dq2.push_front(R[i] + 1);
    for(int j = R[i];j>=L[i];j--){
      while(dq1.back() > j + K) dq1.pop_back();
      while(dq2.back() > j + K) dq2.pop_back();
      dp[j][0] = dp[dq1.back()][1] + pf[dq1.back() - 1] - pf[j - 1];
      dp[j][1] = dp[dq2.back()][0];
      ll nw1 = dp[j][1] + pf[j - 1], nw2 = dp[j][0];
      while(!dq1.empty() && dp[dq1.front()][1] + pf[dq1.front() - 1] < nw1){
        dq1.pop_front();
      }
      dq1.push_front(j);
      while(!dq2.empty() && dp[dq2.front()][0] > nw2){
        dq2.pop_front();
      }
      dq2.push_front(j);
    }
    ans[i] = dp[L[i]][0] - (pf[R[i]] - pf[L[i] - 1] - dp[L[i]][0]);
    while(!dq1.empty()) dq1.pop_back();
    while(!dq2.empty()) dq2.pop_back();
  }
  return ans;
}
