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

vector<ll> fc[100005];
ll cnt[100005];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    for (int i=1; i<=100000; i++){
        for (int j=1; j*j<=i; j++){
            if (i%j != 0) continue;
            if (j*j == i) fc[i].push_back(j);
            else fc[i].push_back(j), fc[i].push_back(i/j);
        }
    }

    ll n; cin >> n;
    ll a[n];
    for (int i=0; i<n; i++) cin >> a[i];

    ll dp[n]; memset(dp, 0, sizeof(dp));
    for (int i=0; i<n; i++){
        dp[i] = cnt[a[i]]+1;
        // for (auto it : fc[a[i]]) cnt[it]++;
        for (auto it : fc[a[i]]) cnt[it] = max(cnt[it], dp[i]);
    }

    ll ans = *max_element(dp, dp+n);
    cout << ans;
    
    return 0;
}