#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#ifdef LOCAL
#include <debug.hpp>
#else
#define dbg(...) false
#endif

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

	int n, m;
	cin >> n >> m;
	vector<i64> v(n);
	for (int i = 0; i < n; i++){
		cin >> v[i];
	}
	vector<int> b(m);
	for (int i = 0; i < m; i++){
		cin >> b[i];
		b[i]--;
	}
	sort(b.begin(), b.end());
	b.erase(unique(b.begin(), b.end()), b.end());
	unordered_map<i64, int> mp;
	bool f = false;
	int ans = 0;
	int mx = 0;
	i64 run = 0;
	int j = 0;
	for (int i = 0; i < n; i++){
		if (j < m && i == b[j]){
			if (!f){
				ans += mp[0];
				f = true;
				//dbg("reach1 {}", mp[0]);
			}
			else{
				ans += mx;
				//dbg("reach2 {}", mx);
				run = 0;
			}
			mp.clear();
			mp[0]++;
			mx = 1;
			j++;
		}
		else{
			run += v[i];
			mp[run]++;
			mx = max(mx, mp[run]);
		}
		//dbg("i = {}, ans = {}", i, ans);
	}
	ans += mx;
	cout << ans << '\n';
}

