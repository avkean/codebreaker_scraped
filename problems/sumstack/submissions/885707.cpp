#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll q;
  cin >> q;
  
  stack <ll> nums;
  vector <ll> ps;
  while (q--){
    ll op;
    cin >> op;
    if (op == 1){
      ll x;
      cin >> x;
      nums.push(x);
      ll start = (ps.empty() ? 0 : ps.back());
      ps.push_back(start+x);
    }
    else if (op == 2){
      nums.pop();
      ps.pop_back();
    }
    else{
      ll x;
      cin >> x;
      cout << ps[x-1] << "\n";
    }
  }
}