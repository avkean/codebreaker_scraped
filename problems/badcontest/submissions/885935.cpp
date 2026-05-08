#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n;
  cin >> n;
  
  ll a[n], b[n];
  ll sumA = 0;
  for (ll i = 0; i < n; ++i){
    cin >> a[i];
    sumA += a[i];
  }
  for (ll i = 0; i < n; ++i) cin >> b[i];
  sort(b, b+n);
  ll idx = n-(n+1)/2;
  //cout << sumA << " " << b[idx] << "\n";
  if (sumA >= b[idx]) cout << "Yes\n";
  else cout << "No\n";
}