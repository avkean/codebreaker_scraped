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

int occ[200005];
bool used[200005];

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    ll n; cin >> n;
    pll a[n];
    for (int i=0; i<n; i++) cin >> a[i].first, a[i].second = i, occ[a[i].first]++;
    ll mx = -1e9;
    for (auto it : a) mx = max(mx, it.first);
    
    bool good = true;
    for (int i=mx; i>mx/2+1; i--){
		if (occ[i] < 2) good = false;
	}
	for (int i=0; i<mx/2+1; i++){
		if (occ[i] >= 1) good = false;
	}
	if (mx%2 == 1 && occ[mx/2+1] != 1) good = false;
	if (mx%2 == 0 && occ[mx/2+1] != 2) good = false;
	
	if (good) cout << "Yes" << "\n";
	else{
		cout << "No";
		return 0;
	}
	
	sort(a, a+n, greater<pll>());
	
	vector<ll> v1, v2;
	ll x = mx;
	for (auto it : a){
		if (x <= mx/2+1) break;
		if (it.first == x) v1.push_back(it.second), used[it.second] = true, x--;
	}
	if (mx%2 == 1){
		for (int i=0; i<n; i++){
			if (a[i].first == mx/2+1){
				v1.push_back(a[i].second);
				used[a[i].second] = true;
				break;
			}
		}
	}
	else{
		for (int i=0; i<n; i++){
			if (a[i].first == mx/2+1){
				v1.push_back(a[i].second); used[a[i].second] = true;
				v1.push_back(a[i+1].second); used[a[i+1].second] = true;
				break;
			}
		}
	}
	x = mx;
	for (auto it : a){
		if (x <= mx/2+1) break;
		if (used[it.second]) continue;
		if (it.first == x) v2.push_back(it.second), used[it.second] = true, x--;
	}
	reverse(v2.begin(), v2.end());
	for (auto it : v2) v1.push_back(it);
	
	for (int i=1; i<(int)v1.size(); i++) cout << v1[i-1] << " " << v1[i] << "\n";
	for (auto it : a){
		if (used[it.second]) continue;
		cout << it.second << " " << v1[mx-it.first+1] << "\n";
	}
	
    return 0;
}
