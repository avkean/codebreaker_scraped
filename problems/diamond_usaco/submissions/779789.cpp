/*observation: use 2 sliding windows*/


#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false); 
    cin.tie(NULL);
    ll n, k;
    cin >> n >> k;
    vector<ll> v(n);
    if (n == 1){
        cout << "1";
        return 0;
    }
    for (ll i = 0; i < n; i++){
        cin >> v[i];
    }
    sort(v.begin(), v.end());
    ll l1 = 0, r1 = 0, l2 = n - 1, r2 = n - 1;
    vector<ll> window1end(n);
    vector<ll> window2start(n);
    window1end[0] = 1;
    window2start[n-1] = 1;
    for (ll i = 1; i < n; i++){
        r1++;
        while (l1 < n && v[r1] - v[l1] > k){
            l1++;
        }
        window1end[i] = r1 - l1 + 1;
    }

    for (ll i = n - 2; i >= 0; i--){
        l2--;
        while (r2 >= 0 && v[r2] - v[l2] > k){
            r2--;
        }
        window2start[i] = r2 - l2 + 1;
    }
    ll ans = 2;
    vector<ll> pfmax(n);
    vector<ll> sfmax(n);
    ll max1 = 0, max2 = 0;
    for (ll i = 0; i < n - 1; i++){
        max1 = max(window1end[i], max1);
        pfmax[i] = max1;
    }
    for (ll i = n - 1; i >= 0; i--){
        max2 = max(window2start[i], max2);
        sfmax[i] = max2;
    }
    for (ll i = 0; i < n - 1; i++){
        ans = max(ans, pfmax[i] + sfmax[i + 1]);
    }
    cout << ans;
}   