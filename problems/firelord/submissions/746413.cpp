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

	int n;
	cin >> n;
	vector<int> a(n), b(n);
	for (int i = 0; i < n; i++){
		cin >> a[i];
	}
	for (int i = 0; i < n; i++){
		cin >> b[i];
	}
	if (n == 1){
		cout << min(a[0], b[0]) << '\n';
		return 0;
	}
	vector<i64> dpa(n, 0), dpb(n, 0);
	dpa[0] = a[0], dpb[0] = b[0];
	{
		i64 mn = min(a[0], b[0]);
		dpa[1] = a[1] + mn;
		dpb[1] = b[1] + mn;
	}
	for (int i = 2; i < n; i++){
		dpa[i] = min(dpb[i-1] + a[i], dpb[i-2] + a[i] + a[i-1]);
		dpb[i] = min(dpa[i-1] + b[i], dpa[i-2] + b[i] + b[i-1]);
	}
	cout << min(dpa.back(), dpb.back()) << '\n';
}
