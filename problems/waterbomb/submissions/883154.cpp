#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
  ll N, d;
  cin >> N >> d;
  vector<ll> t(N);
  for (ll i = 0;i<N;++i){
    cin >> t[i];
  }
  sort(t.begin(),t.end());
  ll minn = LLONG_MAX;
  for (ll i = 0;i<N;++i){
    minn = min(minn,t[i]-(i+1)*d);
  }
  if (minn<0){
    cout << -1;
  }else{
    cout << minn;
  }
  return 0;
}