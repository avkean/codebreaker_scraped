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

const ll INF = 1e15;
ll dp[1005];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n, k, x; cin >> n >> k >> x;
    ll e[n+1];
    for (int i=1; i<=n; i++) cin >> e[i];

    dp[0] = 0;
    for (int i=1; i<k; i++) dp[i] = -INF;
    for (int i=k; i<=n; i++){
        ordered_multiset<ll> ms;
        for (int j=1; j<=i; j++) ms.insert(e[j]);
        dp[i] = *ms.find_by_order(ms.size()-x);
        for (int j=1; j<=i-k; j++){
            ms.erase(ms.find_by_order(ms.order_of_key(e[j])));
            dp[i] = max(dp[i], dp[j]+*ms.find_by_order(ms.size()-x));
        }
    }

    // for (int i=0; i<=n; i++) cout << dp[i] << " "; cout << "\n";
    cout << dp[n];
    
    return 0;
}