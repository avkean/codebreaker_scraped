// Online C++ compiler to run C++ program online
#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main() {
    ll n, p, q, r;
    cin >> n >> p >> q >> r;
    //input + compute prefix sum
    ll a[n+1];
    ll prefix[n+1];
    prefix[0] = 0;
    for (ll i = 1; i <= n; ++i){
        cin >> a[i];
        prefix[i] = prefix[i-1] + a[i];
    }
    bool foundSol = false;
    for (ll w = 1; w < n; ++w){
        
        ll toCheck[3] = {prefix[w-1] + p, prefix[w-1] + p + q, prefix[w-1] + p + q + r};
        
        bool fulfils = true;
        for (ll i = 0; i < 3; ++i){
            ll val = toCheck[i];
            ll idx = lower_bound(prefix, prefix+n+1, val) - prefix;
            if (idx == n+1 || prefix[idx] > val){
                fulfils = false;
                break;
            }
        }
        if (fulfils){
            foundSol = true;
            break;
        }
    }
    if (foundSol) cout << "Yes\n";
    else cout << "No\n";
}