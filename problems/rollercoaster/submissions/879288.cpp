#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, k;
  cin >> n >> k;
  ll a[n];
  set <ll, greater<ll> > window;
  for (ll i = 0; i < n; ++i){
    cin >> a[i];
    if (i < k){
      window.insert(a[i]);
    }
  }
  cout << *window.begin() - *window.rbegin() << " ";
  for (ll i = k; i < n; ++i){
    window.insert(a[i]);
    window.erase(a[i-k]);
    cout << *window.begin() - *window.rbegin();
    if (i < n-1) cout << " ";
  }
  cout << "\n";
}