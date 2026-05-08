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

const int sqrt_n = 317;
ll con[100005];
vector<pll> v[sqrt_n+5];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    ll n, k; cin >> n >> k;
    for (int i=0; i<k; i++){
		ll a, l, d; cin >> a >> l >> d;
		if (d >= sqrt_n){ //brute force update if d is large, because updates < sqrt(n)
			for (int j=0; j<l; j++) con[a+(j*d)]++;
		}
		else v[d].push_back({a, l});
	}
	
	for (int d=1; d<sqrt_n; d++){
        ll df[100005]; memset(df, 0, sizeof(df));
        for (auto [a, l] : v[d]){
            df[a]++;
            if (a+(l*d) <= n) df[a+(l*d)]--;
        }

        for (int i=d; i<=n; i++) df[i] += df[i-d];
        for (int i=1; i<=n; i++) con[i] += df[i];
    }

	for (int i=1; i<=n; i++) cout << con[i] << " ";
    
    return 0;
}