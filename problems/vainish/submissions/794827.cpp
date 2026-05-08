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

ll occ[1000005];
ll dp[1000005];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n; cin >> n;
    ll a[n];
    ll mx = 0;
    for (int i=0; i<n; i++){
        cin >> a[i];
        occ[a[i]]++, mx = max(mx, a[i]);
    };

    dp[0] = 0, dp[1] = occ[1];
    for (int i=2; i<=mx; i++) dp[i] = max(dp[i-2]+occ[i]*i, dp[i-1]);

    cout << dp[mx];
    
    return 0;
}