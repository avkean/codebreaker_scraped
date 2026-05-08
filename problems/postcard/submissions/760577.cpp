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

    ll n, w, h; cin >> n >> w >> h;
    pll cards[n];
    for (int i=0; i<n; i++) cin >> cards[i].first >> cards[i].second;
    sort(cards, cards+n);

    ll dp[n]; fill(dp, dp+n, 1);
    for (int i=0; i<n; i++){
        auto [curw, curh] = cards[i];
        if (w >= curw || h >= curh){
            dp[i] = 0;
            continue;
        }

        for (int j=0; j<i; j++){
            auto [prevw, prevh] = cards[j];
            if (prevw < curw && prevh < curh) dp[i] = max(dp[i], dp[j]+1);
        }
    }

    // for (auto it : dp) cout << it << " ";
    cout << *max_element(dp, dp+n);
    
    return 0;
}