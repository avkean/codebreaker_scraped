#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 998244353
int main(){
  ll n;
  cin >> n;
  
  vector < pair <ll, ll> > jobs(n);
  for (ll i = 0; i < n; ++i) cin >> jobs[i].first >> jobs[i].second;
  
  sort(jobs.begin(), jobs.end(), [](auto& a, auto& b){
    if (a.second != b.second) return a.second < b.second;
    else return a.first < b.first;
  });
  
  ll t = 0;
  for (ll i = 0; i < n; ++i){
    if (t + jobs[i].first > jobs[i].second){
      cout << "No\n";
      return 0;
    }
    t += jobs[i].first;
  }
  
  cout << "Yes\n";
}