// Online C++ compiler to run C++ program online
#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n, k;
    cin >> n >> k;
    ll c[n];
    ll m = 0, sum = 0;
    vector <ll> sorted;
    for (ll i = 0; i < n; ++i){
        cin >> c[i];
        if (c[i] < 0) m++;
        if (c[i] > 0) m--;
        sum += c[i];
        sorted.push_back(c[i]);
    }
    sorted.push_back(k);
    sort(sorted.begin(), sorted.end(), [](ll a, ll b){
        return llabs(a) < llabs(b);
    });
    ll ans = sum;
    ll prev = 0;
    for (ll i : sorted){
        if (llabs(i) > k) break;
        ll cur = llabs(i);
        ll diff = cur - prev;
        sum += diff*m;
        if (i < 0) m--;
        if (i > 0) m++;
        ans = max(ans, sum);
        prev = cur;
    }
    cout << ans << "\n";
}