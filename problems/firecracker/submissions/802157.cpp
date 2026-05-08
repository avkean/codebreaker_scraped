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

    ll n; cin >> n;
    pll f[n];
    for (int i=0; i<n; i++) cin >> f[i].first >> f[i].second;
    sort(f, f+n);

    priority_queue<ll, vector<ll>, greater<ll>> pq;
    ll res = 0, ans = 0;
    for (int i=0; i<n; i++){
        auto [x, y] = f[i];
        while (!pq.empty() && pq.top()-x <= 0) res -= pq.top(), pq.pop();
        pq.push(x+y); res += x+y;

        ans = max(ans, (ll)(res-pq.size()*x));
    }

    cout << ans;
    
    return 0;
}