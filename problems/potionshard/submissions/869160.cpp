#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 998244353
int main(){
  ll n;
  cin >> n;
  
  ll a[n+1];
  
  priority_queue <ll, vector <ll>, greater <ll> > pq;
  
  ll chosen = 0;
  ll best = 0;
  ll tot = 0;
  
  for (ll i = 1; i <= n; ++i){
    cin >> a[i];
    pq.push(a[i]);
    tot += a[i];
    chosen++;
    
    while (!pq.empty() && tot < 0){
      tot -= pq.top();
      chosen--;
      pq.pop();
    }
    
    best = max(best, chosen);
  }
  
  cout << best << "\n";
}