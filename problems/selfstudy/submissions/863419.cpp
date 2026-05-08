#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n, m; 
vector<ll> A, B;

bool check(ll mid){
  ll count = 0; 
  for (ll i =0 ; i < n ; i++){
    ll d = mid/max(A[i],B[i]) + 1*(mid%max(A[i],B[i]) != 0);
    if (d > m and A[i] > B[i]) count = count + m + (mid - m*A[i])/B[i] + 1*((mid - m*A[i])%B[i] != 0);
    else count += d;
    if (count > m*n) {return false;}
  }
  
  if (count <= m*n) {return true;}
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> n >> m;
  A.resize(n);
  B.resize(n);
  ll ans = 0;
  for (ll i = 0 ; i < n ; i++){cin >> A[i];}
  for (ll i = 0 ; i < n ; i++){cin >> B[i];}
  ll low = 0, high = 1e18;
  while (low <= high){
    ll mid = low + (high-low)/2;
    if (check(mid)){low = mid + 1; ans = max(ans, mid);}
    else {high = mid - 1;}
  }
  cout << ans;
}