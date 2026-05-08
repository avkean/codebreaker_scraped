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

const ll INF = 1e15;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n, k; cin >> n >> k;
    ll a[n+1];
    for (int i=1; i<=n; i++) cin >> a[i];

    ll lo = 1, hi = 200000, ans = 0;
    while (lo <= hi){
        ll mid = (lo+hi)>>1;
        ll v[n+1];
        for (int i=1; i<=n; i++){
            if (a[i] >= mid) v[i] = 1;
            else v[i] = -1;
        }

        ll prf[n+1]; prf[0] = 0;
        for (int i=1; i<=n; i++) prf[i] = prf[i-1]+v[i];
        
        ll mn = INF;
        bool good = false;
        for (int i=k; i<=n; i++){
            mn = min(mn, prf[i-k]);
            if (prf[i]-mn > 0){
                good = true;
                break;
            }
        }

        if (good) lo = mid+1, ans = max(ans, mid);
        else hi = mid-1;
    }

    cout << ans;
    
    return 0;
}