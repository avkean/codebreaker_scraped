#include <bits/stdc++.h> //code from editorial
using namespace std;
using ll = long long;
int main() {
    ll m, k; cin >> m >> k;
    map<ll,int> mp;
    for(int i=0;i<1000000;i++) { // brute force last 6 digits
        bool ok = 1;
        for(auto j: to_string(i)) if(j==56) ok=0;
        if(!ok) continue;
        mp[i%m]++;
    }
    ll ans = (k / m) + 1;
    ll a = k / 1'000'000;
    for(ll i = 1e6 * a; i <= k; i++) if(!(i%m)) { // brute force 1e6 * a to k
        bool ok = 1;
        for(auto j: to_string(i)) if(j=='8') ok=0;
        if(!ok) continue;
        ans--;
    }
    for(int i=0;i<a;i++) { // brute force first 6 digits up to a-1
        bool ok = 1;
        for(auto j: to_string(i)) if(j=='8') ok=0;
        if(!ok) continue;
        ans -= mp[(m-(i*1'000'000LL%m))%m];
    }
    cout << ans;
}