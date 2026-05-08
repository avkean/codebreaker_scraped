#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n;
    cin >> n;
    
    unordered_map <ll, vector <ll> > pos;
    for (ll i = 1; i <= n; ++i){
      ll num;
      cin >> num;
      pos[num].push_back(i);
    }
    
    ll q;
    cin >> q;
    while (q--){
      ll l, r, x;
      cin >> l >> r >> x;
      
      ll start = lower_bound(pos[x].begin(), pos[x].end(), l) - pos[x].begin();
      ll end = upper_bound(pos[x].begin(), pos[x].end(), r) - pos[x].begin();
      cout << end - start << "\n";
    }
}