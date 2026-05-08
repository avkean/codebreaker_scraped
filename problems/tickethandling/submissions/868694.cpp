#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  queue <ll> ichi, ni;
  ll q;
  cin >> q;
  while (q--){
    ll op;
    cin >> op;
    if (op == 1){
      ll x, y;
      cin >> x >> y;
      if (x == 1) ichi.push(y);
      else ni.push(y);
    }
    else{
      //type 2 first
      if (!ni.empty()){
        cout << ni.front() << "\n";
        ni.pop();
        continue;
      }
      if (!ichi.empty()){
        cout << ichi.front() << "\n";
        ichi.pop();
        continue;
      }
      cout << -1 << "\n";
    }
  }
}