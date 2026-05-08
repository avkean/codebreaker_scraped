#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
typedef long long ll;



int main() 
{
  
  ll n, q; cin >> n;
  vector<pair<ll,ll>> A(n+1);
  vector<ll> B(n);
  for (ll i = 0 ; i <= n; i++){
    ll a; cin >> a;
    A[i] = {a,i};
  }
  for (ll i = 0 ; i < n; i++){
    cin >> B[i];
  }
  
  sort(A.begin(), A.end());
  sort(B.begin(), B.end());
  
  vector<ll> curr(n), next(n);
  for (ll i = 0; i < n; i++){
    curr[i] = A[i].first - B[i];
    next[i] = A[i+1].first - B[i];
    if (i > 0){
      curr[i] = max(curr[i], curr[i-1]);
    }
  }
  
  for(ll i= n-2; i >= 0; i--){
    next[i] = max(next[i], next[i+1]);
  }
  
  map<ll,ll> ans;
  for (ll i = 0 ; i <= n ;i++){
    if (i == 0){ans[A[i].second] = next[i];}
    else if (i == n){ans[A[i].second] = curr[i-1];}
    else{
      ans[A[i].second] = max(curr[i-1], next[i]);
    }
  }
  for (ll i = 0; i <= n; i++){
    cout << ans[i] << " ";
  }
}