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

    int n; cin >> n;
    gp_hash_table<string, vector<pii>> mp;
    gp_hash_table<string, int> ans;
    for (int i=0; i<n; i++){
        string s; cin >> s;
        int t; cin >> t;
        if (t == 1){
            int x; cin >> x;
            if (mp[s].empty()) mp[s].push_back({x, 1});
            else{
                if (x == mp[s].back().first) mp[s].back().second++;
                else{
                    ans[s] = max(ans[s], mp[s].back().second);
                    mp[s].push_back({x, 1});
                }
            }
            ans[s] = max(ans[s], mp[s].back().second);
        }
        else cout << ans[s] << "\n";
    }
    
    return 0;
}