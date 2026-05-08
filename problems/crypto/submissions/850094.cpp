#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ll unsigned long long
#define ordered_set tree<ll, null_type, less<ll>, rb_tree_tag, tree_order_statistics_node_update>
#define mod 1000000007
int main(){
    ll n;
    cin >> n;
    
    ordered_set wocao;
    ll pailie[n+1];
    
    ll f[n+2]; //f[i]: i*(i-1)*(i-2)*...*2*1
    f[0] = 1;
    for (ll i = 1; i <= n+1; ++i) f[i] = ((f[i-1]%mod)*(i%mod))%mod;
    
    for (ll i = 1; i <= n; ++i){
      cin >> pailie[i];
      wocao.insert(pailie[i]);
    }
    
    ll pos = 0;
    //cnt all permutations before it
    for (ll i = 1; i <= n; ++i){
      ll cur = pailie[i];
      //get all elements less
      ll noLess = wocao.order_of_key(cur);
      pos  = (pos%mod + ((noLess%mod)*(f[n-i]%mod)%mod))%mod;
      wocao.erase(cur);
    }
    
    pos = (pos+1)%mod;
    cout << pos << "\n";
}