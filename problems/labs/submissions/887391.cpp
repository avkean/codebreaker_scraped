#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll q;
  cin >> q;
  unordered_map <string, ll> lab;
  unordered_map <ll, ll> cnt;
  while (q--){
    ll op;
    cin >> op;
    if (op == 1){
      string name;
      ll target;
      cin >> name >> target;
      if (!lab.count(name)){
        lab[name] = target;
        cnt[target]++;
        continue;
      }
      cnt[lab[name]]--;
      cnt[target]++;
      lab[name] = target;
    }
    else{
      ll l;
      cin >> l;
      cout << cnt[l] << "\n";
    }
  }
}