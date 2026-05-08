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

void solve(){
    ll a1, c1, a2, c2, x; cin >> a1 >> c1 >> a2 >> c2 >> x;
    ll ans = LLONG_MAX;
    if (c1*a2 < c2*a1){
        for (int i=0; i<a1; i++){
            ll rem = x-(i*a2);
            ll cost = (((rem+(a1-1))/a1)*c1)+(i*c2);
            ans = min(ans, cost);
        }
    }
    else{
        for (int i=0; i<a2; i++){
            ll rem = x-(i*a1);
            ll cost = (((rem+(a2-1))/a2)*c2)+(i*c1);
            ans = min(ans, cost);
        }    
    }

    cout << ans << "\n";
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int q; cin >> q;
    while (q--) solve();
    
    return 0;
}