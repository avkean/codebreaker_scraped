#include "race.h"
#include <bits/stdc++.h>
using namespace std;

const long long MAXN = 200005;
const long long INF = 2e18;
map<long long,long long> a[MAXN];

vector<pair<long long,long long>> adj[MAXN];
long long k;
long long dfs(long long n, long long p, long long len, long long depth) {
  long long ans = INF;
  for (auto i:adj[n]) {
    if (i.first == p) continue;
    ans = min(ans, dfs(i.first,n,len+i.second, depth+1));
    //now you add them
    if (a[n].size() < a[i.first].size()) swap(a[n], a[i.first]);
    for (auto x:a[i.first]) {
      if (a[n].find(len*2+k-x.first)!=a[n].end()) {
        ans = min(ans, a[n][len*2+k-x.first]+x.second-depth*2);
      }
    }
	for (auto x:a[i.first]) {
		if (a[n].find(x.first)!=a[n].end()) a[n][x.first] = min(a[n][x.first], x.second);
		else a[n][x.first] = x.second;
	}
  }
  if (a[n].find(len+k) != a[n].end()) {
    ans = min(ans, a[n][len+k]-depth);
  }
  if (a[n].find(len)!=a[n].end())a[n][len] = min(a[n][len], depth);
  else a[n][len] = depth;
  return ans;
}

int best_path(int N, int K, int H[][2], int L[]) {
  k = K;
  for (int i = 0; i < N-1; i++) {
    adj[H[i][0]].push_back({H[i][1], L[i]});
    adj[H[i][1]].push_back({H[i][0], L[i]});
  }
  long long ans = dfs(0, -1, 0, 0);
  if (ans == INF) return -1;
  else return ans;
}

