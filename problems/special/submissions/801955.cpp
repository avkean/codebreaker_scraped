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

int opt[10];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n; cin >> n;
    string a[n];
    for (int i=0; i<n; i++) cin >> a[i];

    int res = 1;
    for (char c : a[0]) opt[c-'0'] = 1;
    for (int i=1; i<n; i++){
        int curans = 0;
        for (char c : a[i]) curans = max(curans, opt[c-'0']+1);
        for (char c : a[i]) opt[c-'0'] = max(opt[c-'0'], curans);
        res = max(res, curans);
    }

    cout << n-res;
    
    return 0;
}