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

bool valid[215];
int pref[215];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    for (int i=1; i<=210; i++){
        if (i%2 == 0 || i%3 == 0 || i%5 == 0 || i%7 == 0) valid[i] = true;
    }
    for (int i=1; i<=210; i++) pref[i] = pref[i-1]+valid[i];
    
    ll q; cin >> q;
    for (int i=0; i<q; i++){
        ll a; cin >> a;
        ll v = a/210, r = a%210;
        ll ans = a-(v*pref[210]+pref[r]);

        cout << ans << "\n";
    }
    
    return 0;
}