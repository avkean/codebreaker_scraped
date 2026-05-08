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
	vector<int> a(n), b(n);
	multiset<pair<i64, int>> ms, msd;
	for (int i = 0; i < n; i++){
		cin >> a[i] >> b[i];
		ms.emplace(a[i], i);
		msd.emplace(a[i] + b[i], i);
	}
	if (n == 1){
		cout << a.front() << '\n';
		return 0;
	}
	vector<int> taken(n, 0);
	i64 ans = 0;
	while (m--){
		if (m == 0 || ms.size() == 1 || msd.empty()){
			auto [lo, i] = *ms.begin();
			ans += lo;
			ms.erase(ms.begin());
			if (taken[i] == 0){
				taken[i] = 1;
				ms.emplace(b[i], i);
			}
			taken[i]++;
			continue;
		}
		auto [lo, i] = *ms.begin();
		auto [lo2, i2] = *++ms.begin();
		auto [lod, id] = *msd.begin();
		if (lo + lo2 <= lod){
			ans += lo;
			ms.erase(ms.begin());
			if (taken[i] == 0){
				msd.erase(msd.find({a[i] + b[i], i}));
				taken[i] = 1;
				ms.emplace(b[i], i);
			}
			taken[i]++;
		}
		else{
			ans += a[id];
			msd.erase(msd.begin());
			ms.erase(ms.find({a[id], id}));
			ms.emplace(b[id], id);
			taken[id] = 1;
		}
	}
	cout << ans << '\n';
}


//n = 5, m = 4, a = [4, 62, 6, 73, 45], b = [83, 61, 38, 32, 20]
