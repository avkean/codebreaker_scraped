#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll x, y, b;
  cin >> x >> y >> b;
  ll res = 0;
  ll p = 1;
  while (x > 0 || y > 0){
    ll n = x%b, m = y%b;
    ll cur = (n+m)%b;
    res += (cur*p);
    p *= b;
    x /= b; y /= b;
  }
  cout << res << "\n";
}