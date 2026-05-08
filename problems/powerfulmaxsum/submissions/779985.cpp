#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
    
#define ll long long
#define ull unsigned long long
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n, l, x; cin >> n >> l >> x;
    ll a[n+1];
    for (int i=1; i<=n; i++) cin >> a[i];

    ll pref[n+1], mnpref[n+1];
    pref[0] = 0, mnpref[0] = 0;
    for (int i=1; i<=n; i++){
        pref[i] = pref[i-1]+a[i];
        mnpref[i] = min(mnpref[i-1], pref[i]);
    }

    ll ans = 0;
    multiset<ll> ms;
    for (int i=1; i<=n; i++){ //i is the current right endpoint
        ms.insert(pref[i-1]+(i-1)*x);
        ll k = i-l; //left endpoint of subarray
        if (k >= 0) ans = max(ans, pref[i]-mnpref[k]+l*x);
        if (k-1 >= 0) ms.erase(ms.find(pref[k-1]+(k-1)*x));

        if (l >= 1) ans = max(ans, pref[i]+i*x-(*ms.begin()));
    }

    cout << ans;
    
    return 0;
}