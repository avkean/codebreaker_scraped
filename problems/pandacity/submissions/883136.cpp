#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
  ll N, B;
  cin >> N >> B;
  if (B < N-1){
    cout << -1;
    return 0;
  }
  vector<ll> resident(N);
  ll total = 0;
  for (ll i = 0;i<N;++i){
    ll val;
    cin >> val;
    resident[i] = val;
    total += val;
  }
  sort(resident.begin(),resident.end(),greater<ll>());
  cout << (N-2)*resident[0] + total;
  return 0;
}