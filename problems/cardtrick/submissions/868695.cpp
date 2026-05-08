#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, k;
  cin >> n >> k;
  
  multiset <ll> sw;
  ll a[n];
  for (ll i = 0; i < n; ++i){
    cin >> a[i];
    if (i < k) sw.insert(a[i]);
  }
  
  ll firstElement = LLONG_MAX;
  ll length = 0;
  ll nxtElement = k;
  while (!sw.empty()){
    auto best = sw.upper_bound(firstElement);
    if (best == sw.begin()) break;
    best--;
    length++;
    firstElement = *best;
    //cout << "Element chosen: " << *best << "\n";
    sw.erase(best);
    if (nxtElement < n){
      sw.insert(a[nxtElement]);
      nxtElement++;
    }
  }
  cout << length << "\n";
}