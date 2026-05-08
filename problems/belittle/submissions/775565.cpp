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

    ll n, q; cin >> n >> q;
    ll a[n];
    for (int i=0; i<n; i++) cin >> a[i];

    ll mnpref[n], mnsuf[n], mxpref[n], mxsuf[n];
    mnpref[0] = a[0], mxpref[0] = a[0];
    mnsuf[n-1] = a[n-1], mxsuf[n-1] = a[n-1];
    for (int i=1; i<n; i++) mnpref[i] = min(mnpref[i-1], a[i]), mxpref[i] = max(mxpref[i-1], a[i]);
    for (int i=n-2; i>=0; i--) mnsuf[i] = min(mnsuf[i+1], a[i]), mxsuf[i] = max(mxsuf[i+1], a[i]);

    for (int i=0; i<q; i++){
        ll s, l, r; cin >> s >> l >> r;
        ll resl = mnpref[s-1]*mxpref[s-1]+l;
        ll resr = mnsuf[s+1]*mxsuf[s+1]+r;

        ll ans = min(resl, resr);
        cout << ans << "\n";
    }
    
    return 0;
}