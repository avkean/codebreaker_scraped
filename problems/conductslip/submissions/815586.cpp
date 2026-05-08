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

    ll c, l, k; cin >> c >> l >> k;
    ll n[l], h[l], s[c+1];
    for (int i=0; i<l; i++) cin >> n[i];
    for (int i=0; i<l; i++) cin >> h[i];
    for (int i=0; i<c+1; i++) cin >> s[i];

    ll res = 0;
    priority_queue<ll, vector<ll>, greater<ll>> abv;
    priority_queue<ll> blw;
    for (int i=0; i<l; i++){
        if (n[i] >= k) abv.push(h[i]), res += h[i];
        else blw.push(h[i]);
    }

    ll cnt = 0;
    while (abv.size() > c) res -= abv.top(), abv.pop();
    while (abv.size()+cnt < c) res += blw.top(), blw.pop(), cnt++;

    ll ans = res-s[cnt];
    while (cnt <= c && !abv.empty() && !blw.empty()){
        res -= abv.top(), abv.pop();
        res += blw.top(), blw.pop(); cnt++;
        ans = max(ans, res-s[cnt]);
    }

    cout << ans;

    return 0;
}