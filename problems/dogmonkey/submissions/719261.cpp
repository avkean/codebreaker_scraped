#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1e9+7;
int main(){
    ll a, b; cin >> a >> b;
    if(abs(a-b) > 1){
        cout << '0' << endl;
        return 0;
    }
    ll fac_a=1, fac_b=1;
    // factorial de a
    for(ll i=2; i<=a; i++){
        fac_a *= i;
        fac_a %= MOD;
    }
    // factorial de b
    for(ll i=2; i<=b; i++){
        fac_b *= i;
        fac_b %= MOD;
    }
    // yes
    if(abs(a-b) == 0) cout << (fac_a*fac_b*2) % MOD << endl;
    if(abs(a-b) == 1) cout << (fac_a*fac_b) % MOD << endl;
    return 0;
}