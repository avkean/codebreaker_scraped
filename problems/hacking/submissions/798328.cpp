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

int up[500005], hack[500005];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, m; cin >> n >> m;
    for (int i=0; i<m; i++){
        int t; cin >> t;
        if (t == 1){
            int x, y; cin >> x >> y;
            up[x]++, hack[y]++;
        }
        else if (t == 2){
            int x, y; cin >> x >> y;
            up[x]--, hack[y]--;
        }
        else if (t == 3){
            int x; cin >> x;
            cout << hack[x] << "\n";
        }
        else{
            int x; cin >> x;
            cout << up[x] << "\n";
        }
    }
    
    return 0;
}