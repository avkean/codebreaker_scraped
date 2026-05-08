#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, k;
  cin >> n >> k;
  
  ll r[n+1][k+1], g[n+1][k+1];
  vector < pair <ll, ll> > req[k+1];
  for (ll i = 1; i <= n; ++i){
    for (ll j = 1; j <= k; ++j){
      cin >> r[i][j];
      req[j].push_back({r[i][j], i});
    }
  }
  for (ll i = 1; i <= n; ++i){
    for (ll j = 1; j <= k; ++j){
      cin >> g[i][j];
    }
  }
  for (ll i = 1; i <= k; ++i) sort(req[i].begin(), req[i].end());
  
  ll idxOk[k+1], curKnowledge[k+1];
  memset(idxOk, 0, sizeof(idxOk)); memset(curKnowledge, 0, sizeof(curKnowledge));
  
  ll cnt[n+1]; memset(cnt, 0, sizeof(cnt));
  
  queue <ll> doneAll;
  ll ans = 0;
  while (true){
    for (ll topic = 1; topic <= k; ++topic){
      while (idxOk[topic] < n && req[topic][idxOk[topic]].first <= curKnowledge[topic]){
        cnt[req[topic][idxOk[topic]].second]++;
        if (cnt[req[topic][idxOk[topic]].second] == k) doneAll.push(req[topic][idxOk[topic]].second);
        idxOk[topic]++;
      }
    }
    if (doneAll.empty()) break;
    ans++;
    ll curOne = doneAll.front();
    doneAll.pop();
    for (ll topic = 1; topic <= k; ++topic){
      curKnowledge[topic] += g[curOne][topic];
    }
  }
  cout << ans << "\n";
}