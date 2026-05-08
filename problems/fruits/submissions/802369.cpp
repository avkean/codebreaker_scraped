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

    ll n, k; cin >> n >> k;
    ll g[n], e[n];
    for (int i=0; i<n; i++) cin >> g[i];
    for (int i=0; i<n; i++) cin >> e[i];

    queue<pll> q;
    ll rem = 0, ans = 0;
    for (int i=0; i<n; i++){
        q.push({g[i], i});
        while (!q.empty() && q.front().second+k < i) q.pop();
        while (!q.empty()){
            auto [f, idx] = q.front();
            ll mn = min(e[i], f);
            q.front().first -= mn, e[i] -= mn;
            ans += mn;
            if (q.front().first == 0) q.pop();
            else break;
        }
    }

    cout << ans;
    
    return 0;
}