#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() 
{
 ll n, k; cin >> n >> k;
 vector<char> strg(n);
 for (ll i =0; i < n ;i++) cin >> strg[i];
 vector<ll> J (n), O(n), I(n);
 J[0] += (strg[0] == 'J');
 O[0] += (strg[0] == 'O');
 I[0] += (strg[0] == 'I');
 for (ll i = 1 ; i < n; i++){
   J[i] = J[i-1] + (strg[i] == 'J');
   O[i] = O[i-1] + (strg[i] == 'O');
   I[i] = I[i-1] + (strg[i] == 'I');
 }
 ll ans = LLONG_MAX;
 for (ll i = 0; i < n; i++){
   if (strg[i] == 'J' and J[i] >= k){
     ll near_O = lower_bound(O.begin(), O.end(), k+O[i]) - O.begin();
     ll near_I = lower_bound(I.begin(), I.end(), k+I[near_O]) - I.begin();
     ll offset = lower_bound(J.begin(), J.end(), J[i]-k+1) - J.begin();
     //cout << i << " " << near_O << " "<< near_I << " " << i - offset << endl;
     if (near_I != n and (near_I - i + 1) + (i-offset) - 3*k >= 0) ans = min(ans, (near_I - i + 1) + (i-offset) - 3*k);
   }
 }
 if (ans == LLONG_MAX) cout << -1;
 else cout << ans;
 
}