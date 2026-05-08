#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	//cout.tie(0);
	int n;
	cin >> n;
	if(n == 1){
		cout << -1;
		return 0;
	}
	vector <int> a(n);
	vector <int> b(n);
	for(int i = 0; i < n; i++){
		cin >> a[i];
	}
	for(int i = 0; i < n; i++){
		cin >> b[i];
	}
	int total = -1;
	for(int i = 0; i < n; i++){
		for(int j = 0; j < n; j++){
			int c = a[i] * b[j] - b[i] * a[j];
			if(c > 0){
				total = max(total, c);
			}
		}
	}
	cout << total;
}
