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

bool manacher(string s, ll mnl){ //mnl is min length of palindrome
    string t = "^";
    for (char c : s) t += '#', t += c;
    t += "#$";
    
    ll sz = t.size();
    vector<ll> r(sz, 0);
    ll c = 0, rb = 0;
    
    for (int x=1; x<sz-1; x++){
        ll mir = 2*c-x;
        if (x < rb) r[x] = min(rb-x, r[mir]);
        
        while (t[x+r[x]+1] == t[x-r[x]-1]) r[x]++;
        
        if (x+r[x] > rb) c = x, rb = x+r[x];
        if (r[x] >= mnl) return true;
    }
    
    return false;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n; cin >> n;
    string a[n];
    for (int i=0; i<n; i++) cin >> a[i];

    ll dp[n]; memset(dp, 0, sizeof(dp));
    dp[0] = 1;
    gp_hash_table<char, ll> fst, lst;
    gp_hash_table<string, ll> db;
    ll mx = 0, l = 0; //l is the length of the longest subsequence ending with a palindrome
    for (int i=0; i<n; i++){
        char c1 = a[i][0], c2 = a[i][1];
        string s; s += a[i][1], s += a[i][0];
        if (i != 0){
            dp[i] = max({dp[i], fst[c1]+1, lst[c1]+1});
            dp[i] = max(dp[i], lst[c2]+1);
            dp[i] = max(dp[i], db[s]+1);
        }
        if (manacher(a[i], 2)){
            dp[i] = max(dp[i], mx+1);
            l = max(l, dp[i]);
        }
        else dp[i] = max(dp[i], l+1);

        string r1 = a[i].substr(a[i].length()-2, 2);
        db[r1] = max(db[r1], dp[i]);
        char r2 = a[i][a[i].length()-2];
        fst[r2] = max(fst[r2], dp[i]);
        char r3 = a[i].back();
        lst[r3] = max(lst[r3], dp[i]);

        // cout << r1 << " " << r2 << " " << r3 << "\n";

        mx = max(mx, dp[i]);
    }

    // for (auto it : dp) cout << it << " ";
    // cout << "\n";

    ll ans = *max_element(dp, dp+n);
    cout << ans;
    
    return 0;
}