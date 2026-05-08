#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, m;
  cin >> n >> m;
  
  vector <ll> count[26];
  for (ll i = 0; i < n; ++i){
    string s;
    cin >> s;
    ll cnt[26];
    memset(cnt, 0, sizeof(cnt));
    //cout << "String " << i << ": " << s << "\n";
    for (ll j = 0; j < m; ++j) cnt[s[j]-'a']++;
    for (ll l = 0; l < 26; ++l){
      //cout << "Letter " << (char)(l + 'a') << " appears ";
      //cout << cnt[l] << " times\n";
      count[l].push_back(cnt[l]);
    }
  }
  
  for (ll i = 0; i < 26; ++i) sort(count[i].begin(), count[i].end());
  
  priority_queue < pair <ll, ll>,
  vector < pair <ll, ll> >,
  greater < pair <ll, ll> > > pq;
  
  ll final[26]; memset(final, 0, sizeof(final));
  
  for (ll i = 0; i < 26; ++i){
    //minimum cost to increase some count is (no <=) - (no >)
    ll wocao = upper_bound(count[i].begin(), count[i].end(), final[i]) - count[i].begin();
    ll kuso = n - wocao;
    pq.push({wocao - kuso, i});
  }
  
  ll noInc = 0;
  while (noInc < m){
    ll minCost = pq.top().first;
    ll chr = pq.top().second;
    pq.pop();
    final[chr]++;
    ll wocao = upper_bound(count[chr].begin(), count[chr].end(), final[chr]) - count[chr].begin();
    ll kuso = n - wocao;
    pq.push({wocao - kuso, chr});
    noInc++;
  }
  
  for (ll i = 0; i < 26; ++i){
    for (ll j = 0; j < final[i]; ++j) cout << (char)(i + 'a');
  }
  cout << "\n";
}