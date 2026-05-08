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

const ll INF = 1e18;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n; cin >> n;

    set<pll> s;
    ll ans = 0;
    for (int i=0; i<n; i++){
        ll l, r; cin >> l >> r;
        auto it = s.lower_bound({l, -INF});
        if (it != s.begin() && l <= prev(it)->second) it--;

        vector<set<pll>::iterator> v;
        ll nl = l, nr = r;
        while (it != s.end() && it->first <= r){
            if (it->second >= l){
                nl = min(nl, it->first);
                nr = max(nr, it->second);
                v.push_back(it); it++;
            }
        }

        for (auto it : v) s.erase(it);
        s.insert({nl, nr});
        ans -= v.size(); ans++;
        cout << ans << "\n";
    }
    
    return 0;
}