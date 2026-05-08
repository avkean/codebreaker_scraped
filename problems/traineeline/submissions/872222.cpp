#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll q;
    cin >> q;
    
    deque < pair <ll, ll> > wocao; //(number, height)
    while (q--){
      ll op;
      cin >> op;
      if (op == 1){
        ll h, x;
        cin >> h >> x;
        
        wocao.push_back({x, h});
      }
      else{
        ll x;
        cin >> x;
        ll ans = 0;
        ll noPpl = 0;
        while (!wocao.empty() && noPpl < x){
          noPpl += wocao.front().first;
          ans += wocao.front().second * wocao.front().first;
          if (noPpl > x){
            //delete the extra
            ll surplus = noPpl - x;
            noPpl = x;
            ans -= surplus*wocao.front().second;
            //update current block
            wocao.front().first = surplus;
            break;
          }
          wocao.pop_front();
        }
        cout << ans << "\n";
      }
    }
}