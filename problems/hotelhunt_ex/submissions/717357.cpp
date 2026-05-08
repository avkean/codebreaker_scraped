#include <bits/stdc++.h>
using namespace std;
#define int long long
int32_t main() {
	cin.tie(0)->sync_with_stdio(0);
	int n,r,c;
	cin >> n >> r >> c;
	vector <int> a(n),b(n);
	vector <pair<int, int>> v(n);
	for (int i=0;i<n;i++){
		cin >> a[i] >> b[i];
		v[i].first = a[i];
		v[i].second = b[i];
	}
	sort(a.begin(),a.end());
	sort(b.begin(),b.end());
	int lx = a[n/2], lx1 = a[n/2-1];
	int ly = b[n/2], ly1 = b[n/2-1];
	int total = 0;
	
	for (int i=0;i<n;i++){
		total += abs(v[i].first - lx) + abs(v[i].second - ly);
		if (n%2==1) {
			cout << abs(v[i].first - lx) + abs(v[i].second - ly) << " ";
		} else {
			int x = v[i].first, y = v[i].second;
			cout << max(max(abs(x-lx) + abs(y-ly), abs(x-lx) + abs(y-ly1)), max(abs(x-lx1) + abs(y-ly), abs(x-lx1) + abs(y-ly1))) << " ";
		}
	}

	return 0;
}
