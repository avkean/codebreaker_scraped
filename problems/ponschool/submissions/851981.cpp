#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
	int n; cin >> n;
	pair <int, int> a[n];
	for (int i = n-1; i >= 0; i--){
		cin >> a[i].first >> a[i].second;
		a[i].second--; // thanks Pan. Also I'm dumb I forgot zero indexing
	}
	int b[n];
	for (int i = 0; i < n; i++){
		b[i] = 0;
	}
	int total = 0;
	int current = 0;
	for (int i = 0; i < n; i++){
		if (a[i].first == 2){
			current++;
			b[a[i].second]++;
		}
		else {
			if (b[a[i].second] > 0){
				b[a[i].second]--;
				current--;
			}
		}
		total = max(total, current);
	}
	if (current>0){
		cout << -1;
		return 0;
	}
	cout << total;
	return 0;
}