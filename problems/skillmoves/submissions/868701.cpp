#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, k;
  cin >> n >> k;
  
  vector < pair <ll, ll> > me(n);
  for (ll i = 0; i < n; ++i) cin >> me[i].first;
  for (ll i = 0; i < n; ++i) cin >> me[i].second;
  sort(me.begin(), me.end());
  
  ll curScore = 0;
  priority_queue <ll> window;
  ll nxt = 0;
  ll chosen = 0;
  while (chosen < k){
    while (nxt < n && me[nxt].first <= curScore){
      //cout << "Pushing score " << me[nxt].second << " onto window\n";
      window.push(me[nxt].second);
      nxt++;
    }
    if (window.empty()) break;
    ll best = window.top();
    //cout << "Choosing " << best << "\n";
    window.pop();
    curScore += best;
    chosen++;
  }
  cout << curScore << "\n";
}