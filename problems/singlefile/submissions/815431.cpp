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

int n;
ll h[1000005], dis[1000005];
void discr(){
    vector<int> unq_v;
    unq_v.reserve(n);
    for (int i=1; i<=n; i++) unq_v.push_back(h[i]);
    sort(unq_v.begin(), unq_v.end());
    unq_v.erase(unique(unq_v.begin(), unq_v.end()), unq_v.end());
    for (int i=1; i<=n; i++) dis[i] = lower_bound(unq_v.begin(), unq_v.end(), h[i])-unq_v.begin()+1;
}

ll l[1000005], r[1000005];
ll fw[1000005];
void update(int x, ll v){ //x CANNOT BE 0, fenwick is 1-indexed
    for (; x<=n; x+=x&(-x)) fw[x] += v; 
}
ll sum(int x){
    ll res = 0;
    for(; x; x-=x&(-x)) res += fw[x];
    return res;
}
ll r_sum(int l, int r){ return sum(r)-sum(l-1); }

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n;
    for (int i=1; i<=n; i++) cin >> h[i];
    discr();

    for (int i=1; i<=n; i++){
        l[i] = r_sum(dis[i]+1, n);
        update(dis[i], 1);
    }
    memset(fw, 0, sizeof(fw));
    for (int i=n; i>=1; i--){
        r[i] = r_sum(1, dis[i]-1);
        update(dis[i], 1);
    }

    ll ans = 0;
    for (int i=1; i<=n; i++) ans += l[i]*r[i];

    cout << ans;
    
    return 0;
}