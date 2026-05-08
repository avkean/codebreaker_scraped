#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 

using namespace std;
using namespace __gnu_pbds; 

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define ull unsigned long long
#define llll __int128
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INF = 1e18;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    ll n, k; cin >> n >> k;
    ll e[n], p[n];
    for (int i=0; i<n; i++) cin >> e[i];
    for (int i=0; i<n; i++) cin >> p[i];

    gp_hash_table<ll, bool> seen;
    gp_hash_table<ll, ll> res;
    seen[0] = true, res[0] = 0;
    ll enj = 0, sec = 0, ans = -INF;
    for (int i=0; i<n; i++){
        enj += e[i], sec += e[i]+p[i];
        if (seen[sec-k]) ans = max(ans, enj-res[sec-k]);

        if (!seen[sec]) res[sec] = enj;
        else res[sec] = min(res[sec], enj);
        seen[sec] = true;
    }

    if (ans == -INF) cout << "NO";
    else cout << ans;
    
    return 0;
}