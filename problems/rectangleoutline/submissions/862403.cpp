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

ll grid[5005][5005];
ll prf[5005][5005];
bool good[5005];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n, m; cin >> n >> m;
    ll ans = 0;
    for (int i=1; i<=n; i++){
        for (int j=1; j<=m; j++){
            char x; cin >> x;
            if (x == '.') grid[i][j] = 1;
            else grid[i][j] = 0;
        }
    }

    for (int i=0; i<=n; i++) prf[i][0] = 0;
    for (int i=1; i<=n; i++){
        for (int j=1; j<=m; j++) prf[i][j] = prf[i][j-1]+grid[i][j];
    }

    for (int l=1; l<=m; l++){
        for (int r=l; r<=m; r++){
            ll cur = -1;
            for (int k=1; k<=n; k++) good[k] = (prf[k][r]-prf[k][l-1] == r-l+1);
            
            for (int k=1; k<=n; k++){
                if (grid[k][l]+grid[k][r] < 2) cur = -1;
                if (good[k]){
                    ans = max(ans, (ll)(r-l+1));
                    if (cur == -1) cur = k;
                    else ans = max(ans, (k-cur+1)*(r-l+1));
                }
            }
        }
    }
    
    cout << ans;
    
    return 0;
}