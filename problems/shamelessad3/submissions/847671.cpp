#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n;
    cin >> n;
    
    ll a[n+2];
    a[0] = 0; a[n+1] = 0;
    for (ll i = 1; i <= n; ++i) cin >> a[i];
    
    stack <ll> left, right; //monostack to count closest element that is smaller to the left
    left.push(0);
    
    ll toLeft[n+1], toRight[n+1];
    for (ll i = 1; i <= n; ++i){
      while (!left.empty() && a[left.top()] >= a[i]) left.pop();
      toLeft[i] = left.top();
      left.push(i);
    }
    
    right.push(n+1);
    for (ll i = n; i >= 1; --i){
      while (!right.empty() && a[right.top()] >= a[i]) right.pop();
      toRight[i] = right.top();
      right.push(i);
    }
    
    ll maximum = 0;
    for (ll i = 1; i <= n; ++i){
      ll lb = toLeft[i]+1, ub = toRight[i]-1;
      maximum = max(maximum, a[i]*(ub - lb+1));
    }
    
    cout << maximum << "\n";
}