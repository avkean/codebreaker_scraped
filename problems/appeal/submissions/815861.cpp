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

gp_hash_table<string, int> occ;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n; cin >> n;
    string s[n];
    for (int i=0; i<n; i++) cin >> s[i];

    ll ans = 0;
    ordered_multiset<string> ms;
    for (int i=n-1; i>=0; i--){
        ans += ms.size()-ms.order_of_key(s[i])-occ[s[i]];
        occ[s[i]]++; ms.insert(s[i]);
    }
    
    cout << ans;
    
    return 0;
}