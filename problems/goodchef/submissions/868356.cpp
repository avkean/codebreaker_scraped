#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n, q;
    cin >> n >> q;
    
    ll noTypes = 0;
    vector < priority_queue <ll> > wocao(n);
    
    while (q--){
      ll op;
      cin >> op;
      if (op == 1){
        ll x, y;
        cin >> x >> y;
        if (wocao[x].empty() || wocao[x].size() == 0) noTypes++;
        wocao[x].push(y);
      }
      else{
        //query
        if (noTypes < n){
          cout << -1 << "\n";
          continue;
        }
        ll ans = 0;
        for (ll i = 0; i < n; ++i){
          ll best = wocao[i].top();
          wocao[i].pop();
          ans += best;
          if (wocao[i].empty() || wocao[i].size() == 0) noTypes--;
        }
        cout << ans << "\n";
      }
      //cout << "No of types after query: " << noTypes << "\n";
    }
}