#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n;
  cin >> n;
  
  ll a[n];
  for (ll i = 0; i < n; ++i) cin >> a[i];
  
  vector <ll> swaps;
  for (ll i = 0; i < n-1; ++i){
    bool canStop = true;
    for (ll j = 0; j < n-i-1; ++j){
      if (a[j] > a[j+1]){
        swap(a[j], a[j+1]);
        swaps.push_back(j+1);
        canStop = false;
      }
    }
    if (canStop) break;
  }
  
  cout << swaps.size() << "\n";
  for (ll i : swaps) cout << i << "\n";
}