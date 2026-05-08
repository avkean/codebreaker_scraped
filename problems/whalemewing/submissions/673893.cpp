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

const ll INF = 1e15;
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n; cin >> n;
    gp_hash_table<string, vector<pll>> sh;
    for (int i=0; i<n; i++){
        string s; ll m; cin >> s >> m;
        if (sh[s].empty()) sh[s].push_back({m, i});
        else sh[s].push_back({sh[s].back().first+m, i});
    }

    ll mx = -INF;
    for (auto it : sh) mx = max(mx, it.second.back().first);
    vector<string> win;
    for (auto it : sh){
        if (it.second.back().first == mx) win.push_back(it.first);
    }

    vector<pair<int, string>> ans;
    for (string it : win){
        for (int i=0; i<sh[it].size(); i++){
            if (sh[it][i].first >= mx){
                ans.push_back({sh[it][i].second, it});
                break;
            }
        }
    }
    sort(ans.begin(), ans.end());

    cout << ans.front().second;
    
    return 0;
}