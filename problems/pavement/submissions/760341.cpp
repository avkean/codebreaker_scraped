#include <bits/stdc++.h>
using namespace std;

int main(){
	int n, q, k; cin >> n >> q >> k;
	vector <pair <int, int> > v;
	for (int i = 1; i <= q; i++) {
		int l, r; cin >> l >> r;
		if (l == r) continue;
		v.push_back({l, r});
	}
	int p[n + 3] = {0}, pref[n + 3] = {0};
	while(k--){
		int l, r; cin >> l >> r;
		if(l == r) continue;
		p[l]++;
		p[r + 1]--;
	}
	for (int i = 1; i <= n; i++) p[i] += p[i - 1];
	for (int i = 1; i <= n; i++) pref[i] = pref[i - 1] + min(1, p[i]);
	int mx = 1;
	for (auto [i, j] : v){
		mx = max(mx, j - i + 1);
		if (pref[j] - pref[i - 1] >= 3){
			cout << -1;
			return 0;
		}
		if(pref[j] - pref[i - 1] == 2){
			if(!p[j] || !p[i]){
				cout << -1;
				return 0;
			}
		}
	}
	int cnt = 1;
	for (int i = 1; i <= n; i++){
		if (p[i] && p[i - 1]) {
			cnt--;
			if(!cnt)cnt = mx;
		}
		cout << cnt << ' ';
		cnt++; if(cnt > mx) cnt -= mx;
	}
}